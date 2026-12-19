// 制作：ChatGPT（Codex）｜任务：使用游戏已有 Unity 插件入口，给 LIGHTS_OUT 的本地画面增加独立浮窗选项
// Included inside UI.cpp's anonymous namespace. No changes to serialized level files.
namespace light6 {
using namespace ::lightmodel;
static State current;
// Resolve optional bindings separately: missing lighting APIs must not disable translation.
static P (*fieldOf)(P,const char*);
static P (*fieldObject)(P,P);
static P (*fieldType)(P);
static int (*typeCode)(P);
static void (*readFloat)(P,P,P);
static void (*writeFloat)(P,P,P);
static P volumeK,lampK,exposureK,singleK,getScene,sceneName,sceneLoaded,sceneCount,sceneAt,profileM;
static bool coreReady(){
    if(volumeK&&profileM&&singleK)return true;
    auto lib=GetModuleHandleW(L"GameAssembly.dll");if(!lib)return false;
#define L6API(f,n) f=reinterpret_cast<decltype(f)>(GetProcAddress(lib,"il2cpp_" #n));if(!f)return false
    L6API(fieldOf,class_get_field_from_name);L6API(fieldObject,field_get_value_object);
    L6API(fieldType,field_get_type);L6API(typeCode,type_get_type);
    L6API(readFloat,field_get_value);L6API(writeFloat,field_set_value);
#undef L6API
    volumeK=klass("UnityEngine.Rendering","Volume");lampK=klass("ITB.Scenario","ITBPlayerLightsOverride");
    exposureK=klass("UnityEngine.Rendering.HighDefinition","Exposure");singleK=klass("System","Single");
    if(!volumeK||!singleK)return false;
    profileM=class_get_method_from_name(volumeK,"get_profile",0);
    return profileM!=nullptr;
}
static P sceneHandle;
static bool ready(){
    if(!coreReady()||!lampK||!exposureK||!goM||!sceneIndex)return false;
    if(getScene&&sceneName&&sceneLoaded&&sceneCount&&sceneAt&&sceneHandle)return true;
    auto go=klass("UnityEngine","GameObject"),sc=klass("UnityEngine.SceneManagement","Scene"),sm=klass("UnityEngine.SceneManagement","SceneManager");
    if(!go||!sc||!sm)return false;
    sceneHandle=class_get_method_from_name(sc,"get_handle",0);
    getScene=class_get_method_from_name(go,"get_scene",0);sceneName=class_get_method_from_name(sc,"get_name",0);
    sceneLoaded=class_get_method_from_name(sc,"get_isLoaded",0);sceneCount=class_get_method_from_name(sm,"get_sceneCount",0);
    sceneAt=class_get_method_from_name(sm,"GetSceneAt",1);
    return getScene&&sceneName&&sceneLoaded&&sceneCount&&sceneAt&&sceneHandle;
}
static bool isLevel(P boxed){
    if(!boxed)return false;P sc=object_unbox(boxed);if(!sc)return false;
    P index=call(sceneIndex,sc);if(!index||*static_cast<int*>(object_unbox(index))!=37)return false;
    P ok=call(sceneLoaded,sc);return ok&&*static_cast<bool*>(object_unbox(ok))&&str(call(sceneName,sc))==L"LIGHTS_OUT";
}
// The active scene is often GameCore; check the actual additive scene instead.
static bool sceneId(int& result){
    if(!ready())return false;
    P n=call(sceneCount);if(!n)return false;int count=*static_cast<int*>(object_unbox(n));
    if(count<0||count>128)return false;
    result=0;
    for(int i=0;i<count;i++){
        auto scene=call(sceneAt,nullptr,&i);if(!scene)return false;
        if(!isLevel(scene))continue;
        auto h=call(sceneHandle,object_unbox(scene));if(!h)return false;
        result=*static_cast<int*>(object_unbox(h));break;
    }
    return true;
}
static P ref(P o,const char* name){
    auto f=o?fieldOf(object_get_class(o),name):nullptr;
    return f?fieldObject(f,o):nullptr;
}
static P scalar(P o,const char* name){
    auto f=o?fieldOf(object_get_class(o),name):nullptr;
    return f&&typeCode(fieldType(f))==0x0c?f:nullptr; // IL2CPP_TYPE_R4 only
}
static P localExposure(P v){
    // Volume.profile is Unity's on-demand instance for this volume. Never edit sharedProfile.
    auto shared=ref(v,"sharedProfile");if(!shared||str(call(nameM,shared))!=L"LightsOut")return nullptr;
    auto own=call(profileM,v);if(!own||own==shared)return nullptr;
    auto list=ref(own,"components");if(!list)return nullptr;
    auto cl=object_get_class(list),n=call(class_get_method_from_name(cl,"get_Count",0),list);
    auto at=class_get_method_from_name(cl,"get_Item",1);if(!n||!at)return nullptr;
    int count=*static_cast<int*>(object_unbox(n));
    for(int i=0;i<count&&i<64;i++){
        P fx=call(at,list,&i);if(fx&&object_get_class(fx)==exposureK)return ref(fx,"fixedExposure");
    }
    return nullptr;
}
struct Controls {
    P component[3]{},field[3]{},param[3]{},getter[3]{},setter[3]{};
    bool present(int i)const{return component[i]!=nullptr;}
    bool collect(){
        for(auto k:{volumeK,lampK})for(P c:objects(k,false)){
            if(!c)continue;bool lamp=k==lampK;auto label=str(call(nameM,c));
            int id=target(37,label.c_str(),lamp);if(id<0)continue;
            auto go=call(goM,c);if(!go||!isLevel(call(getScene,go)))continue;
            if(component[id])return false;
            if(!lamp){auto shared=ref(c,"sharedProfile");if(!shared||str(call(nameM,shared))!=L"LightsOut")continue;}
            auto f=scalar(c,lamp?"flashlightIntensity":"weight");if(!f)continue;
            component[id]=c;field[id]=f;
            if(!lamp){
                auto p=localExposure(c);if(!p)continue;
                auto t=object_get_class(p);getter[id]=class_get_method_from_name(t,"get_value",0);setter[id]=class_get_method_from_name(t,"set_value",1);
                if(getter[id]&&setter[id])param[id]=p;
            }
        }
        return present(0)||present(1)||present(2);
    }
    bool read(int id,Values& out){
        float v=0;readFloat(component[id],field[id],&v);if(!std::isfinite(v))return false;
        if(id==2){out.lamp=v;return true;}
        out.weight=v;
        if(param[id]){
            auto f=call(getter[id],param[id]);if(!f||object_get_class(f)!=singleK){param[id]=nullptr;return true;}
            out.ev=*static_cast<float*>(object_unbox(f));out.hasEv=true;
        }
        return std::isfinite(out.ev);
    }
    bool write(int id,Values v){
        if(v.hasEv&&param[id])call(setter[id],param[id],&v.ev);
        float x=id==2?v.lamp:v.weight;writeFloat(component[id],field[id],&x);
        Values got;if(!read(id,got))return false;
        return (id==2?got.lamp:got.weight)==x&&(!v.hasEv||(got.hasEv&&got.ev==v.ev));
    }
};
}
