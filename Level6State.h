// 制作：ChatGPT（Codex）｜任务：熄灯关亮度开关与恢复逻辑，纯本地，无持久化
#pragma once
#include <cmath>
#include <cwchar>
namespace lightmodel {
struct Keys {
    bool down=false, focused=false;
    bool press(bool here,bool held){
        bool fire=here && focused && held && !down;
        focused=here; down=held; return fire;
    }
};
inline int target(int index,const wchar_t* name,bool lamp){
    if(index!=37 || !name)return -1;
    if(lamp)return !std::wcscmp(name,L"FlashlightOverride")?2:-1;
    return !std::wcscmp(name,L"Postprocess")?0:!std::wcscmp(name,L"Postprocess_2")?1:-1;
}
struct Values {float ev=0,weight=1,lamp=0;bool hasEv=false;};
struct State {
    bool enabled=false,seen[3]{};
    Values base[3]{};
};
struct Request { bool on=false,bypass=false; int ev=0; float lamp=.001f; };
inline Values output(Values v,int id,Request next){
    if(!next.on)return v;
    if(id==2)v.lamp=next.lamp;
    else if(next.bypass||(!v.hasEv&&next.ev))v.weight=0.f;
    else if(v.hasEv)v.ev-=float(next.ev);
    return v;
}
// Freshly resolved controls are valid only for this call. Never keep scene pointers between frames.
template<class Controls> bool apply(State& state,Controls& items,Request next){
    if(!next.on&&!state.enabled)return true;
    if(next.ev<0||next.ev>6||!std::isfinite(next.lamp)||next.lamp<0||next.lamp>6)return false;
    State plan=state;Values before[3]{};bool used[3]{};bool any=false;
    for(int i=0;i<3;i++){
        if(!items.present(i)){if(state.seen[i])return false;continue;}
        if(!next.on&&!state.seen[i])continue;
        if(!items.read(i,before[i]))return false;
        if(!state.seen[i]){plan.base[i]=before[i];plan.seen[i]=true;}
        else if(plan.base[i].hasEv!=before[i].hasEv)return false;
        used[i]=true;any=true;
    }
    if(!any)return false;
    for(int i=0;i<3;i++)if(used[i]&&!items.write(i,output(plan.base[i],i,next))){
        for(int j=i;j>=0;j--)if(used[j])items.write(j,before[j]);
        return false;
    }
    plan.enabled=next.on;state=next.on?plan:State{};return true;
}
}
