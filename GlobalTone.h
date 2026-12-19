// 制作：ChatGPT（Codex）｜任务：用独立的 Unity HDRP 运行时 Volume 实现跨场景调光
// Only used by the game UI thread. No monitor-wide gamma ramp and no serialized changes.
namespace generalfx {
using namespace light6;
constexpr wchar_t tag[]=L"ITBZ.Local.VisualTools.27432716";
struct Vec4 {float x,y,z,w;};
static P goClass,colorClass,gammaClass,v4Class,newGo,addComponent,addEffect,destroy,keep,setName,globalM;
static P (*createObject)(P);
static bool initialized=false;
static P method(P klass_,const char* name,int count){
    if(!klass_)return nullptr;P iter=nullptr;
    while(auto m=class_get_methods(klass_,&iter))if(!method_is_generic(m)&&method_get_param_count(m)==count&&!strcmp(method_get_name(m),name))return m;
    return nullptr;
}
static bool initApi(){
    if(initialized)return true;
    if(!light6::coreReady()||!profileM)return false;
    auto lib=GetModuleHandleW(L"GameAssembly.dll");if(!lib)return false;
    createObject=reinterpret_cast<decltype(createObject)>(GetProcAddress(lib,"il2cpp_object_new"));
    goClass=klass("UnityEngine","GameObject");v4Class=klass("UnityEngine","Vector4");
    colorClass=klass("UnityEngine.Rendering.HighDefinition","ColorAdjustments");gammaClass=klass("UnityEngine.Rendering.HighDefinition","LiftGammaGain");
    auto prof=klass("UnityEngine.Rendering","VolumeProfile");
    newGo=method(goClass,".ctor",0);addComponent=method(goClass,"AddComponent",1);addEffect=method(prof,"Add",2);
    destroy=method(obj,"Destroy",1);keep=method(obj,"DontDestroyOnLoad",1);setName=method(obj,"set_name",1);globalM=method(volumeK,"set_isGlobal",1);
    initialized=createObject&&goClass&&v4Class&&colorClass&&gammaClass&&newGo&&addComponent&&addEffect&&destroy&&keep&&setName&&globalM;
    return initialized;
}
static bool invokeOk(P m,P o,P a=nullptr){if(!m)return false;P err=nullptr,args[]={a};runtime_invoke(m,o,args,&err);return !err;}
static P asType(P k){return type_get_object(class_get_type(k));}
static bool number(P vol,const char* field,float v){
    auto f=scalar(vol,field);if(!f)return false;writeFloat(vol,f,&v);float read=0;readFloat(vol,f,&read);return read==v;
}
static P findVolume(){
    // Resolve by name instead of keeping unrooted managed references across frames.
    for(auto v:objects(volumeK,false))if(v&&str(call(nameM,v))==tag)return v;
    return nullptr;
}
static P makeVolume(){
    P go=createObject(goClass);if(!go||!invokeOk(newGo,go))return nullptr;
    auto undo=[&]()->P{call(destroy,nullptr,go);return nullptr;};
    if(!invokeOk(setName,go,string_new_utf16(tag,int(std::size(tag)-1))))return undo();
    auto v=call(addComponent,go,asType(volumeK));bool yes=true,no=false;
    if(!v||!number(v,"weight",0)||!invokeOk(globalM,v,&yes)||!number(v,"priority",1000.f))return undo();
    // Unity constructs an empty per-instance profile for this new Volume.
    auto profile=call(profileM,v);if(!profile)return undo();
    if(!call(addEffect,profile,asType(colorClass),&no)||!call(addEffect,profile,asType(gammaClass),&no))return undo();
    if(!invokeOk(keep,nullptr,go))return undo();
    return v;
}
static bool setParameter(P parameter,P valueClass,void* data,size_t bytes,bool active){
    if(!parameter)return false;auto type=object_get_class(parameter);
    auto get=class_get_method_from_name(type,"get_value",0),set=class_get_method_from_name(type,"set_value",1);
    auto enabled=class_get_method_from_name(type,"set_overrideState",1);
    auto prev=call(get,parameter);if(!prev||object_get_class(prev)!=valueClass)return false;
    if(!invokeOk(set,parameter,data)||!invokeOk(enabled,parameter,&active))return false;
    auto result=call(get,parameter);return result&&object_get_class(result)==valueClass&&!memcmp(object_unbox(result),data,bytes);
}
static bool tune(bool enabled,int gammaPct,int evQuarter){
    if(!initApi())return false;
    P v=findVolume();if(!enabled)return !v||number(v,"weight",0);
    if(!v)v=makeVolume();if(!v||!number(v,"weight",0))return false;
    P prof=call(profileM,v);if(!prof||light6::ref(v,"sharedProfile"))return false;
    auto list=light6::ref(prof,"components");if(!list)return false;
    auto cl=object_get_class(list),at=class_get_method_from_name(cl,"get_Item",1);
    auto count=call(class_get_method_from_name(cl,"get_Count",0),list);if(!count||!at||*static_cast<int*>(object_unbox(count))!=2)return false;
    P color=nullptr,lg=nullptr;
    for(int i=0;i<2;++i){auto c=call(at,list,&i);if(!c)continue;auto k=object_get_class(c);if(k==colorClass)color=c;if(k==gammaClass)lg=c;}
    if(!color||!lg)return false;
    // HDRP neutral gamma is (1,1,1,0). W is the master midtone offset.
    Vec4 gamma{1,1,1,(gammaPct-100)*.01f};float ev=evQuarter*.25f;
    if(!setParameter(light6::ref(lg,"gamma"),v4Class,&gamma,sizeof(gamma),gammaPct!=100))return false;
    if(!setParameter(light6::ref(color,"postExposure"),singleK,&ev,sizeof(ev),evQuarter!=0))return false;
    return number(v,"weight",1.f);
}
}
