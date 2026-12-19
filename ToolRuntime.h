// 制作：ChatGPT（Codex）｜任务：连接 Ins 浮窗、鼠标和各页操作。所有 Unity 调用在原定时器内完成。
namespace toolruntime {
using namespace tools;
static lightmodel::Keys ins;
static int scene=0;
static ULONGLONG checkAt=0;
struct CursorState {
    P readLock=nullptr,readShow=nullptr,setLock=nullptr,setShow=nullptr;
    int mode=0;bool visible=false,saved=false;
    void save(){
        saved=false;
        auto k=klass("UnityEngine","Cursor");if(!k)return;
        readLock=class_get_method_from_name(k,"get_lockState",0);readShow=class_get_method_from_name(k,"get_visible",0);
        setLock=class_get_method_from_name(k,"set_lockState",1);setShow=class_get_method_from_name(k,"set_visible",1);
        auto v=call(readShow),l=call(readLock);if(!v||!l||!setLock||!setShow)return;
        mode=*static_cast<int*>(object_unbox(l));visible=*static_cast<bool*>(object_unbox(v));saved=mode>=0&&mode<=2;
    }
    void show(){
        if(!saved)return;
        int freeMode=0;bool yes=true;
        auto l=call(readLock);if(l&&*static_cast<int*>(object_unbox(l)))call(setLock,nullptr,&freeMode);
        auto v=call(readShow);if(v&&!*static_cast<bool*>(object_unbox(v)))call(setShow,nullptr,&yes);
    }
    void restore(){if(saved){saved=false;call(setLock,nullptr,&mode);call(setShow,nullptr,&visible);}}
} cursor;
static void close(bool back){closePanel(back);cursor.restore();}
static void refreshScene(){
    int id=0;if(!light6::sceneId(id)||scene==id)return;
    scene=id;inSix=id!=0;light6::current={};actual[1]=desired[1]=defaults(1);
    pending[1]=err[1]=fallback=false;
    if(tab==1&&drag>=4&&drag<=5&&panel&&GetCapture()==panel)ReleaseCapture();
    invalidate();
}
static void commit(int page){
    if(!pending[page])return;
    pending[page]=false;auto s=desired[page];auto prev=actual[page];bool ok=true;
    if(s.on||prev.on){
        if(page==0){
            ok=generalfx::tune(s.on,s.a,s.b);
            if(!ok&&prev.on&&!generalfx::tune(true,prev.a,prev.b)){
                if(generalfx::tune(false,100,0))actual[0].on=false;
            }
        }else{
            light6::Controls c;auto& snapshot=light6::current;
            ok=inSix&&c.collect()&&lightmodel::apply(snapshot,c,{s.on,s.bypass,s.a,intensities[s.b]});
            if(ok)fallback=s.on&&!s.bypass&&s.a>0&&((snapshot.seen[0]&&!snapshot.base[0].hasEv)||(snapshot.seen[1]&&!snapshot.base[1].hasEv));
        }
    }
    if(ok)actual[page]=s;else desired[page]=actual[page];
    err[page]=!ok;
    if(!ok&&page!=tab)tab=page;
    invalidate();
}
static void update(ULONGLONG now){
    HWND fg=GetForegroundWindow();DWORD pid=0;if(fg)GetWindowThreadProcessId(fg,&pid);
    bool focused=fg&&pid==GetCurrentProcessId()&&!IsIconic(fg);
    bool pressed=ins.press(focused,focused&&(GetAsyncKeyState(VK_INSERT)&0x8000));
    if((panel||light6::current.enabled||pending[1]||pressed)&&(now>=checkAt||pending[1]||pressed)){
        refreshScene();checkAt=now+650;
    }
    // Only mouse edits create pending operations. Closing does not apply or reset a preset.
    commit(0);commit(1);
    if(panel){
        if(!focused||closing||pressed||!IsWindow(owner)||IsIconic(owner))close(focused&&!IsIconic(owner));
        else cursor.show();
    }else{
        if(cursor.saved)cursor.restore();
        if(pressed){
            HWND game=GetAncestor(fg,GA_ROOT);if(!game)return;
            cursor.save();cursor.show();if(!open(game))cursor.restore();
        }
    }
}
}
