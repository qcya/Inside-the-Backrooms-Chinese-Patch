// 制作：ChatGPT（Codex）｜任务：测试浮窗按键边沿、熄灯关独立参数与原样恢复
#include "Level6State.h"
#include <cassert>
#include <cstdio>
using namespace lightmodel;
struct Fake {
    Values values[3]={{2.975104f,1,0,true},{2.975104f,0.8f,0,true},{0,1,.001f,false}};
    int fail=-1,missing=-1;
    bool present(int i){return i!=missing;}
    bool read(int i,Values& out){out=values[i];return true;}
    bool write(int i,Values v){values[i]=v;if(i==fail){fail=-1;return false;}return true;}
};
int main(){
    Keys k;assert(!k.press(false,true));assert(!k.press(true,true));assert(!k.press(true,false));assert(k.press(true,true));
    for(int i=0;i<200;i++)assert(!k.press(true,true));
    assert(!k.press(false,false));assert(!k.press(true,true));assert(!k.press(true,false));assert(k.press(true,true));
    for(int i=0;i<39;i++)assert(target(i,L"Postprocess",false)==(i==37?0:-1));
    assert(target(37,L"Postprocess_2",false)==1&&target(37,L"FlashlightOverride",true)==2);
    assert(target(37,L"Postprocess_1",false)<0&&target(37,L"EndPostprocessVolume",false)<0);
    State s;Fake c;float base=c.values[0].ev;Request start{true,false,3,.5f};
    assert(apply(s,c,{})&&!s.enabled);assert(!apply(s,c,{true,false,7,.5f}));
    for(int n=0;n<50;n++){
        assert(apply(s,c,start));assert(s.enabled&&c.values[0].ev==base-3&&c.values[2].lamp==.5f);
        for(int i=0;i<=6;i++){
            assert(apply(s,c,{true,false,i,float(i)}));assert(c.values[1].ev==base-i&&c.values[2].lamp==float(i));
            assert(apply(s,c,{true,true,i,.2f}));assert(c.values[1].weight==0&&c.values[0].ev==base);
            assert(apply(s,c,start)&&c.values[1].weight==.8f&&c.values[1].ev==base-3);
        }
        assert(apply(s,c,{}));assert(!s.enabled&&c.values[0].ev==base&&c.values[1].weight==.8f&&c.values[2].lamp==.001f);
    }
    for(int i=0;i<3;i++){c.fail=i;assert(!apply(s,c,start));assert(!s.enabled&&c.values[0].ev==base&&c.values[1].ev==base&&c.values[2].lamp==.001f);}
    c.values[1].hasEv=false;assert(apply(s,c,start)&&c.values[1].weight==0);c.missing=1;assert(!apply(s,c,{})&&s.enabled);
    c.missing=-1;assert(apply(s,c,{})&&c.values[1].weight==.8f);puts("PASS: key edges, independent sliders, 50 cycles, fallback, partial failure, rollback, restore");
}
