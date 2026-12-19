# 制作：ChatGPT（Codex）｜任务：Inside the Backrooms 简中补丁离线回归测试
"""Windows, Python 3.9+. Read the game XML; only install in a disposable copy."""
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory
import xml.etree.ElementTree as ET
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent
LANG = Path('Inside the Backrooms_Data/StreamingAssets/Languages')
SOURCE = '9264346e585003160c62e82124283807f9cbf63672879af576c977f6c5e629b5'
TARGET = '098c08b175c43aee7db279cc5b144bb5efbff921ea76f450cf3127eaba291805'


def check(ok, message):
    if not ok:
        raise ValueError(message)


def verify(game):
    src = game / 'ITB-Chinese-27432716.original.bak'
    raw = (src if src.exists() else game / LANG / 'Chinese.xml').read_bytes()
    base = game / 'ITBZ-backup-27432716'
    resources = {k: ((base/k) if (base/k).exists() else game/LANG.parts[0]/k).read_bytes()
                 for k in ('level0', 'globalgamemanagers', 'level1', 'level3', 'level4')}
    # Scene numbers are build indices, not campaign stages. Discover every built-in hint UI.
    marker = struct.pack('<I', 14) + b'PuzzleHintText'
    present = {}
    for i in range(39):
        name = f'level{i}'
        count = (game/LANG.parts[0]/name).read_bytes().count(marker)
        if count:
            present[name] = count
    check(present == {'level1': 1, 'level3': 1, 'level4': 1}, f'Unexpected hint UI: {present}')
    check(hashlib.sha256(raw).hexdigest() == SOURCE, 'Need the unmodified Chinese XML for Build 27432716')
    # The English reference contains a control reference invalid in XML 1.0.
    english = ET.fromstring((game / LANG / 'English.xml').read_bytes().replace(b'&#x3;', b'\n'))
    chinese = ET.fromstring(raw)
    check(len(chinese) == len(english) == 760, 'Unexpected node count')
    patch = json.loads((ROOT / 'translations.json').read_text(encoding='utf-8-sig'))
    extra = ['brightness_info', 'vsync', 'fov']
    check(len(patch) == 106 and set(patch) - {n.tag for n in chinese} == set(extra), 'Unexpected keys')
    text = raw.decode('utf-8-sig')
    for key, value in patch.items():
        replacement = escape(value).replace('\n', '\r\n')
        text = re.sub(f'<{re.escape(key)}>.*?</{re.escape(key)}>',
                      lambda _: f'<{key}>{replacement}</{key}>', text, flags=re.S)
    for k in extra:
        text = text.replace('</Language>', f'  <{k}>{escape(patch[k])}</{k}>\r\n</Language>')
    expected = text.encode('utf-8-sig')
    check(hashlib.sha256(expected).hexdigest() == TARGET, 'Output hash changed')
    new = ET.fromstring(expected)
    check(len(new) == 763 and new.attrib == chinese.attrib, 'Changed structure')
    changed = 0
    for en, old, node in zip(english, chinese, new):
        key = en.tag
        check(key == old.tag == node.tag and not len(node), key)
        check(node.text == patch.get(key, old.text) and node.text.strip(), key)
        changed += int(node.text != old.text)
        tokens = lambda s: re.findall(r'\{[^{}]+\}', s)
        check(tokens(en.text) == tokens(node.text), f'Format: {key}')
        tags = lambda s: re.findall(r'</?(?:color|b)\b[^>]*>', s)
        check(tags(en.text.replace('<color=#red>', '<color=red>')) == tags(node.text), f'Markup: {key}')
    check(changed == 103, 'Unexpected number of changed nodes')
    for marker in ('cd Disk01', '-start backup', 'ETX-121', 'ETX-103', 'BAU-152', 'EXT-118', 'EXP-118'):
        check(marker in text, marker)
    check(new.findtext('morse_code_info').splitlines()[1:] == english.findtext('morse_code_info').splitlines()[1:], 'Morse code')
    print('PASS: XML, keys, duplicate nodes, placeholders, markup, commands, Morse code, SHA-256', flush=True)
    with TemporaryDirectory(prefix='ITB test [简中] ', dir=ROOT) as folder:
        dest = Path(folder)
        xml = dest / LANG / 'Chinese.xml'
        xml.parent.mkdir(parents=True)
        bak = dest / 'ITB-Chinese-27432716.original.bak'

        def run(action, ok=True):
            code = subprocess.call(['cmd.exe', '/d', '/c', action + '.cmd', str(dest)], cwd=ROOT,
                                   env=dict(os.environ, ITB_NO_PAUSE='1'), stdin=subprocess.DEVNULL)
            check(code == (0 if ok else 1), f'{action} returned {code}')

        data = dest / LANG.parts[0]
        dll = data / 'Plugins/x86_64/ITBZ.dll'
        dll.parent.mkdir(parents=True)
        for k, b in resources.items():
            (data/k).write_bytes(b)
        xml.write_bytes(raw)
        run('Validate')
        check(xml.read_bytes() == raw and not bak.exists(), 'Validate wrote data')
        run('Install')
        check(xml.read_bytes() == expected and bak.read_bytes() == raw, 'Install mismatch')
        check(dll.read_bytes() == (ROOT/'ITBZ.dll').read_bytes(), 'Wrong UI plugin')
        huds = {}
        for scene, ref, hint, close, old_font, old_mat in [
            ('level1', 3, 1295424, 1290040, 14380, 369),  # PlayersLobby
            ('level3', 2, 1265904, 1240568, 14455, 18),  # CustomModdedScene
            ('level4', 2, 694864, 669528, 14455, 18),    # GameCore
        ]:
            hud = bytearray(resources[scene])
            for offset, font, material in [(hint, 14446, 20), (close, old_font, old_mat)]:
                check(struct.unpack_from('<iqiq', hud, offset) == (ref, font, ref, material), scene + ' original font pair')
                struct.pack_into('<iqiq', hud, offset, ref, 14453, ref, 396)
            huds[scene] = hud
            check((data/scene).read_bytes() == hud, scene + ' unexpected changes outside HUD pairs')
        check(new.findtext('mirrorbroken_msh') == '一面镜子破碎了...', 'Mirror hint')
        check('<color=red>断线钳</color>' in new.findtext('lock_cut_msg'), 'Lock hint markup')
        check(new.findtext('fuse_puzzle_hint') == '保险丝装齐了，可以合闸了。', 'Fuse box hint')
        for version, reset in [('v1.1.0', tuple(huds)), ('v1.1.1', ('level3', 'level4'))]:
            for scene in reset:
                (data/scene).write_bytes(resources[scene])
                (dest/'ITBZ-backup-27432716'/scene).unlink()
            run('Install')
            check(all((data/k).read_bytes() == v for k, v in huds.items()), 'Upgrade from ' + version)
        # Optional local fixture for upgrades; no older binary is bundled in the distribution.
        legacy = os.environ.get('ITB_PREVIOUS_DLL')
        if legacy:
            previous = Path(legacy).read_bytes()
            check(hashlib.sha256(previous).hexdigest() in ('d48a0ece4559ab26322b8f1bd8eeba0b24db3679692e0845a400d4244e997cce',
                '7eafdb43f42c1beb0d420ef20dad002ab299a7c508fa398dff7de9ae0e0e1106'), 'Legacy plugin')
            dll.write_bytes(previous)
            old_light = dest/'ITB-Level6-backup-27432716'
            old_light.mkdir()
            run('Install', False)
            check(dll.read_bytes() == previous, 'Offline lighting conflict')
            old_light.rmdir()
            run('Install')
            check(dll.read_bytes() == (ROOT/'ITBZ.dll').read_bytes(), 'previous DLL migration')
            print('PASS: offline conflict and previous plugin upgrade', flush=True)
        print('PASS: 39 scenes, 3 HUD pairs of controls, v1.1.0 and v1.1.1 upgrades', flush=True)
        for k in resources:
            check((dest/'ITBZ-backup-27432716'/k).read_bytes() == resources[k], 'Backup ' + k)
        run('Install')
        run('Validate')
        check(xml.read_bytes() == expected and bak.read_bytes() == raw, 'Reinstall mismatch')
        run('Restore')
        run('Restore')
        check(xml.read_bytes() == raw and bak.read_bytes() == raw and not dll.exists(), 'Restore mismatch')
        check(all((data/k).read_bytes() == v for k,v in resources.items()), 'Resource restore')
        for scene in huds:
            (data/scene).write_bytes(b'unknown scene')
            run('Install', False)
            check(not dll.exists() and xml.read_bytes() == raw and (data/scene).read_bytes() == b'unknown scene', 'Unknown ' + scene)
            (data/scene).write_bytes(resources[scene])
        dll.write_bytes(b'other plugin')
        run('Install', False)
        check(dll.read_bytes() == b'other plugin' and xml.read_bytes()==raw, 'Foreign plugin overwritten')
        dll.unlink()
        (data/'level0').write_bytes(b'new build')
        run('Install', False)
        check(not dll.exists() and xml.read_bytes()==raw, 'Partial install')
        (data/'level0').write_bytes(resources['level0'])
        bak.unlink()
        print('Negative tests: the next four commands MUST refuse to write.', flush=True)
        xml.write_bytes(raw + b' ')
        run('Install', False)
        run('Restore', False)
        check(xml.read_bytes() == raw + b' ' and not bak.exists(), 'Unknown build overwritten')
        xml.write_bytes(expected)
        run('Restore', False)
        bak.write_bytes(b'do not replace')
        run('Restore', False)
        check(xml.read_bytes() == expected and bak.read_bytes() == b'do not replace', 'Broken backup accepted')
    print('PASS: validation, install, repeat, restore, unknown build and backup protection')


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit('Usage: python verify.py "PATH TO GAME"')
    verify(Path(sys.argv[1]))
