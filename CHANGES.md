# 修正清单

制作：ChatGPT（Codex）｜任务：Inside the Backrooms 简中补译与校订

v1.2.1：Ins 改为只显示或收起可拖动的工具箱。新增跨关卡伽马与曝光补偿；熄灯关单列区域曝光、手电和关闭区域压暗。两页独立开关，默认均关闭。取代 v1.2.0 的直接切换快捷键。

v1.1.2：对照全部 39 个内置场景，修复三套 `PuzzleHintText` 和“关闭”按钮的字体与材质。v1.1.1 测试版只修改了玩家大厅（`level1`）；本版补上主游戏（`level4`）和自定义地图内置界面（`level3`）。镜子、旧锁、保险丝盒的原文与颜色标签均未改动。

v1.1.0 另在 `Words.h` 中列出菜单词汇，包括建房、工坊、设置与实体。固定标签在菜单加载时预处理，动态标签按面板路径匹配；房主存档说明和搜索状态改用内置 Noto Sans SC 字体及材质。下表仅列出语言表差量，含谜题提示。

| 修正依据 | 键名 |
|---|---|
| 补全开场动作提示；改为游戏设置、实体和排序方式 | `press_any_key`、`game_summary`、`entities`、`filter_by` |
| 新增亮度说明、垂直同步和视野角度 | `brightness_info`、`vsync`、`fov` |
| 还原缺失的受伤疗伤提示 | `almond_water_note` |
| 原译仅有说明标题；参考西语和法语补全物品用途 | `art_room_key_info`、`pipe_info` |
| 同一药品的提示与背包名称对齐 | `calming_pills` |
| 去掉“秘密密码”的重复表述，保留观察对象 | `paintings_note`、`the_locker_code_note` |
| 实际关闭的是通风口的盖板，而非整条管道 | `duct_message` |
| 补回朝右意味着摆错的判断，不揭晓图形 | `shadow_note` |
| 辨明黑暗中的笑脸与看不见的躯体，修正“拥有实体”的歧义 | `smiler_note` |
| 明确面对猎犬时直视双眼的作用 | `hound_note` |
| 纠正遇害者与后来找到照片的队伍、办公室位置的关系 | `partygoer_note` |
| 背包与按键中的 radio 指队友间使用的对讲机 | `radio`、`radio_information`、`use_radio` |
| 区分保险箱刻度值与单个数字，明确换向和顺序 | `the_safebox_note`、`the_flipped_code_note` |
| 关紧漏气阀门；提示所缺的是阀门把手而非整个阀门 | `vulve_message`、`valve_information`、`valve_puzzle_hint` |
| 复活提示由两条拼接，指引玩家循声找门 | `revive_message_1`、`revive_message_2` |
| Fun 是关卡名，与已有欢乐关卡钥匙一致 | `party_hat_information` |
| 明确失踪者与录像带的关系，修正“人被堆放”的歧义 | `corpses_note` |
| 区分短时间的体力增益与泛称的能量 | `moth_jelly_information` |
| 明确装齐保险丝后接通的是电源 | `fuse_puzzle_hint` |
| 录像带中部位对应刚才画面里的死者而非“前一个对象” | `vhs_ear_subtitle`、`vhs_eye_subtitle`、`vhs_fingers_subtitle`、`vhs_foot_subtitle`、`vhs_hand_subtitle`、`vhs_nose_subtitle`、`vhs_teeth_subtitle` |
| 联机创建动作与房主身份区分，修正“体验达人”等误译 | `host`、`host_user`、`host_closed_game` |
| 修正“一条身体手臂”的语病 | `arm_description` |
| 区分废物处理室和水处理室两把钥匙 | `watertreat_room_key`、`wastetreat_room_key` |
| 区分固定油桶、携带的汽油桶与装肉的桶 | `barrels_note_title`、`petrolcan_filled_info` |
| 消除齿轮手柄、拉杆与废弃房间的错指，统一解谜道具和位置 | `gear_lever_handle`、`gear_handle_info`、`gears_note`、`item_trash_note`、`gear_dialogue` |
| 说明两条路上的玩家怎样互相开路 | `bars_note` |
| 3×3 是滑块拼图，不是框架编号 | `crushers_note`、`grid_crusher_note` |
| 指的是接线顺序，不是要输入的电缆密码 | `cablenote_sewerexit_right`、`cablenote_sewerexit_left`、`cablenote_storage` |
| 选项过滤不当用语，并非禁用整个文字聊天 | `words_filter` |
| 明确投掷的是雪球，被击晕的是侏儒 | `snowball_info` |
| 涂鸦用的是喷漆罐，与描述对应 | `spraycan` |
| 名称补明铁锭材质，与对应重量说明匹配 | `ingot_6k`、`ingot_8k`、`ingot_10k` |
| 点燃的是壁炉，烟囱连接供暖系统 | `boilers_note` |
| 修正“其中一个东西拿着它”的指代，区分钥匙与诱饵 | `hotel_escape_note` |
| 恢复书上的罗马数字，同时保留数值 | `book_blue_info`、`book_red_info`、`book_green_info` |
| 喷剂作用于杂草而非昆虫 | `pesticide`、`pesticide_info` |
| 完善启用模组后受影响的成就范围 | `ach_mod_warning` |
| 工牌按颜色区分，编号按相邻两位相加并保留后缀 | `credential_note`、`password_instructions_note` |
| 修正“门电力恢复”，保留红黄插槽增减方向 | `contropanel_puzzle_note` |
| 保留雕像对应的元素线索，消除“海洋与大海”等重复 | `churchstatues_note` |
| 明确帧率上限按每秒计，不是总帧数 | `fps_limit_info` |
| 修正“面临迫近威胁时携带”的错误时序及小队归队表述 | `mothcave_doc_info` |
| Level 8 是层级，不是事件等级 | `radios_info_doc` |
| 补回尖锐物体的采样条件，修正撤离电梯误译 | `caves_jelly_doc_text` |
| 修正“录制寻获录像”的循环解释 | `video_camera_info` |
| 停车场终端明确计数的是异常，排除后方可继续 | `parking_pc_msg_1` |
| 说明面板需依次通电 | `powerpanel_note` |
| 明确符号与地点照片印在背面 | `photo_strip_info` |
| 采集瓶里装的是样本，误差单位为毫升 | `sample`、`moth_error_margin` |
| 明确水位上升和爬梯的先后操作 | `water_rise_note` |
| 修正血腥显示开关及黑色遮挡效果 | `censorblood`、`censorblood_info` |
| 联机列表显示可见房间、模组关卡与模组实体，不是“改装等级” | `active_games`、`modded_level`、`modded_entities` |
| 区分主动倒出和被动泄漏 | `drop_liquid` |
| 恢复色盲滤镜功能名 | `colorblind` |
| 语音激活的灵敏度并非调节音量的增益 | `mic_sensitivity_info` |
| 统一玻璃瓶名称，补回击晕、分散注意与遇袭时投掷的提示 | `crystal_bottle`、`crystal_bottle_info`、`eyeless_entity_doc_body`、`bottlethrow_hint_2` |
| 修复牢房提示多出的加粗标签，对齐英文强调位置 | `incineration_doc_body` |
| 供电报告与背包中的能量电池同名 | `cellsmodule_doc_body` |
| 修正脉冲提示中的断句，并与热脉冲按键同名 | `lightsout_note` |
| 根据失踪特工语境修正西装、结案及最后一句的含义 | `missing_agent_note` |
| 区别房主存档与全员成就、解锁进度 | `host_save_info` |
| 要求停止移动，不是单纯保持安静 | `lightsout_entrace_note` |
| 返回路线纸条指场景里的物品，不是软件功能 | `goback_note` |
