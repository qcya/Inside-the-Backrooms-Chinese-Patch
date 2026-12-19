// 制作：ChatGPT（Codex）｜任务：Inside the Backrooms 27432716 内置菜单简中显示插件
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cstdio>
#include <cwctype>
#include <algorithm>
#include "Words.h"
#include "Level6State.h"
using P=void*;
using S=std::wstring;
namespace {
UINT_PTR timerId; bool busy=false;
#define logline(...) ((void)0)
#define API(F) F(P,domain_get,()) F(P*,domain_get_assemblies,(P,size_t*)) F(P,assembly_get_image,(P)) F(P,class_from_name,(P,const char*,const char*)) F(P,class_get_type,(P)) F(P,type_get_object,(P)) F(P,class_get_method_from_name,(P,const char*,int)) F(P,runtime_invoke,(P,P,P*,P*)) F(P,string_new_utf16,(const wchar_t*,int)) F(wchar_t*,string_chars,(P)) F(int,string_length,(P)) F(size_t,array_length,(P)) F(P,object_unbox,(P)) F(P,thread_current,()) F(P,object_get_class,(P)) F(P,class_get_methods,(P,P*)) F(bool,method_is_generic,(P)) F(const char*,method_get_name,(P)) F(unsigned,method_get_param_count,(P))
#define FIELD(r,n,a) r(*n)a=nullptr;
API(FIELD)
bool link(){auto h=GetModuleHandleW(L"GameAssembly.dll");if(!h)return false;
#define BIND(r,n,a) n=(decltype(n))GetProcAddress(h,"il2cpp_" #n);if(!n){logline(L"API unavailable " L## #n);return false;}
API(BIND)
 return true;}
P klass(const char*ns,const char*n){size_t count=0;auto a=domain_get_assemblies(domain_get(),&count);for(size_t i=0;i<count;++i)if(auto c=class_from_name(assembly_get_image(a[i]),ns,n))return c;return nullptr;}
P call(P m,P obj=nullptr,P x=nullptr,P y=nullptr,P z=nullptr){if(!m)return nullptr;P ex=nullptr,args[]={x,y,z};P r=runtime_invoke(m,obj,args,&ex);if(ex){logline(L"component unavailable: "+std::to_wstring((size_t)m));return nullptr;}return r;}
S str(P s){return s?S(string_chars(s),string_length(s)):L"";}
P activeScene,sceneIndex,drop,options;
P text, font, obj, comp, tr, res, all, findActive, findBy, nameM, parentM, transM, getText, putText, getFont, putFont, bestFit, minSize, activeM, goM, maxSize, sizeM;
bool init(){if(!link()||!domain_get()||!thread_current())return false;
 text=klass("UnityEngine.UI","Text");font=klass("UnityEngine","Font");obj=klass("UnityEngine","Object");comp=klass("UnityEngine","Component");tr=klass("UnityEngine","Transform");res=klass("UnityEngine","Resources");P go=klass("UnityEngine","GameObject");
 if(!text||!font||!obj||!comp||!tr||!res||!go){logline(L"waiting for UI classes");return false;}
 auto m=[](P k,const char*n,int count)->P{P it=nullptr;while(auto f=class_get_methods(k,&it))if(!method_is_generic(f)&&method_get_param_count(f)==count&&!strcmp(method_get_name(f),n))return f;return nullptr;};all=m(res,"FindObjectsOfTypeAll",1);findActive=m(obj,"FindObjectsOfType",1);findBy=m(obj,"FindObjectsByType",2);nameM=m(obj,"get_name",0);parentM=m(tr,"get_parent",0);transM=m(comp,"get_transform",0);getText=m(text,"get_text",0);putText=m(text,"set_text",1);getFont=m(text,"get_font",0);putFont=m(text,"set_font",1);bestFit=m(text,"set_resizeTextForBestFit",1);minSize=m(text,"set_resizeTextMinSize",1);maxSize=m(text,"set_resizeTextMaxSize",1);sizeM=m(text,"get_fontSize",0);goM=m(comp,"get_gameObject",0);activeM=m(go,"get_activeInHierarchy",0);
 auto manager=klass("UnityEngine.SceneManagement","SceneManager"),scene=klass("UnityEngine.SceneManagement","Scene");
 if(manager&&scene){activeScene=m(manager,"GetActiveScene",0);sceneIndex=m(scene,"get_buildIndex",0);}
 drop=klass("UnityEngine.UI","Dropdown");if(drop)options=m(drop,"get_options",0);
 S flags=L"methods: ";for(auto v:{all,findActive,findBy,nameM,parentM,transM,getText,putText,getFont,putFont,bestFit,minSize,maxSize,sizeM,activeM,goM})flags+=v?L'1':L'0';logline(flags);
 return all&&nameM&&parentM&&transM&&getText&&putText&&getFont&&putFont;}
std::vector<P> objects(P k,bool active){int none=0;auto ty=type_get_object(class_get_type(k));P r=active&&findBy?call(findBy,nullptr,ty,&none):active&&findActive?call(findActive,nullptr,ty):call(all,nullptr,ty);if(!r)return {};auto a=(P*)r+4;return std::vector<P>(a,a+array_length(r));}
S path(P t){S result;auto a=call(transM,t);for(int j=0;a&&j<21;++j){result=L"/"+str(call(nameM,a))+result;a=call(parentM,a);}return result;}
bool chinese(const S&s){for(auto c:s)if(c>=0x4e00&&c<=0x9fff)return true;return false;}
S fold(S s){for(auto&c:s)if(c>='a'&&c<='z')c-=32;while(!s.empty()&&iswspace(s.back()))s.pop_back();return s;}
S translated(const S&v,const S&p){auto has=[&](const wchar_t*t){return p.find(t)!=S::npos;};auto u=fold(v);
 if(has(L"/WorkshopUI/")){
  if(!has(L"/SubHeader/")&&!has(L"/Dropdown List/")&&!has(L"/UploadTab/")&&!has(L"/Header/"))return {};
  if(has(L"/InputField")&&!has(L"/Placeholder"))return {};
  if(has(L"(Clone)")&&!has(L"/Dropdown List/"))return {};
  return lookup(workshop,u);
 }
 if(has(L"/SettingsMenu/")){if(has(L"/MicrophoneSelect/"))return {};return lookup(settings,u);}
 if(has(L"/ModdingSection_1/")||has(L"/ActiveEntities/"))return lookup(entities,u);

 if(has(L"/CreateGameUI/")||has(L"/ContinueGameUI/")){
  if(has(L"/NameSelect/")){
   if(u.rfind(L"GAME OF ",0)==0&&has(L"/StaticName/"))return v.substr(8)+L" 的房间";
   if(has(L"/InputField")||has(L"/StaticName/"))return {};
  }
  if(u.rfind(L"BEST TIME:",0)==0){S t=v.substr(10);for(auto&[a,b]:times){size_t i;while((i=fold(t).find(a))!=S::npos)t.replace(i,a.size(),b);}return L"最佳用时："+t;}
  if(u==L"LEVEL #FUN")return L"欢乐关卡";
  if(u==L"LEVEL #- 0.1")return L"层级 -0.1";
  if(u.rfind(L"LEVEL #",0)==0)return L"层级 "+v.substr(7);
  return lookup(room,u);
 }
 if(has(L"/FadeBackground/"))return lookup(room,u);
 return {};
}
// Translate option labels in the workshop sort control, never the Steam query or mod data.
void warmSort(){
 if(!drop||!options)return;
 for(auto d:objects(drop,false)){
  if(!d||path(d).find(L"/WorkshopUI/DownloadTab/SubHeader/Dropdown (Legacy)")==S::npos)continue;
  auto list=call(options,d);if(!list)continue;auto c=object_get_class(list);
  auto count=call(class_get_method_from_name(c,"get_Count",0),list);
  auto get=class_get_method_from_name(c,"get_Item",1);if(!count||!get||*(int*)object_unbox(count)!=4)continue;
  for(int i=0;i<4;i++){
   auto opt=call(get,list,&i);if(!opt)continue;auto k=object_get_class(opt);
   auto label=fold(str(call(class_get_method_from_name(k,"get_text",0),opt)));auto to=lookup(workshop,label);
   auto set=class_get_method_from_name(k,"set_text",1);if(to.empty()||!set)continue;
   call(set,opt,string_new_utf16(to.data(),(int)to.size()));logline(L"prefilled sort: "+to);
  }
 }
}
#include "Level6.h"
#include "GlobalTone.h"
#include "ToolsPanel.h"
#include "ToolRuntime.h"
void tick(){static bool ready=false;static int frames=0;if(!ready){if(++frames<50)return;ready=init();if(!ready)return;}
 if(!thread_current())return;
 try {toolruntime::update(GetTickCount64());} catch(...) {toolruntime::close(false);}
 static ULONGLONG nextScene=0;static bool inMenu=true,warmed=false;const auto now=GetTickCount64();
 if(activeScene&&sceneIndex&&now>=nextScene){
  nextScene=now+450;auto scene=call(activeScene);auto idx=scene?call(sceneIndex,object_unbox(scene)):nullptr;
  if(idx){int n=*(int*)object_unbox(idx);inMenu=(n==0);if(!inMenu)warmed=false;logline(L"scene index: "+std::to_wstring(n));}
 }
 if(!inMenu)return;
 auto items=objects(text,true);if(items.empty())return;
 logline(L"UI objects: "+std::to_wstring(items.size()));
 P sc=nullptr;static bool zh=false;std::vector<std::pair<P,S>> labels;int cn=0;
 for(auto t:items){if(!t)continue;if(!findActive&&!findBy&&goM&&activeM){P go=call(goM,t);P a=go?call(activeM,go):nullptr;if(!a||!*(bool*)object_unbox(a))continue;}
 auto v=str(call(getText,t));if(v.empty()||v.size()>180)continue;
 if(chinese(v)){if(v==L"按任意键开始游戏"||v==L"设置"||v==L"创建房间"||v==L"选择关卡"||v==L"屏幕模式"||v==L"创意工坊"||v==L"重置实体"||v==L"游戏总结"||v==L"单机游戏"||v==L"退出"||v==L"图形"||v==L"当前关卡实体"||v==L"游戏设置")cn++;
 if(!sc){auto f=call(getFont,t);if(f&&str(call(nameM,f)).find(L"NotoSansSC")!=S::npos)sc=f;}}
 labels.emplace_back(t,v);}
 if(cn)zh=true;
 if(!zh)return;
 if(!sc&&(!warmed||cn))for(P f:objects(font,false))if(f&&str(call(nameM,f)).find(L"NotoSansSC")!=S::npos){sc=f;break;}
 if(!sc)return;
 if(!warmed&&cn){
  auto allText=objects(text,false);
  if(allText.size()>350){
   warmed=true;logline(L"preloading menu: "+std::to_wstring(allText.size()));
   for(auto t:allText){if(!t)continue;auto v=str(call(getText,t));if(v.size()>180)continue;
    auto p=path(t);if(p.find(L"/==UI CANVAS/")==S::npos)continue;
    if(p.find(L"/SubHeader/Dropdown (Legacy)/")!=S::npos||p.find(L"/AddEntity/EntitySelect/")!=S::npos||p.find(L"/SettingsOptionSlot_")!=S::npos&&p.find(L"Selector/Log")!=S::npos){if(call(getFont,t)!=sc)call(putFont,t,sc);}
    if(!v.empty()&&!chinese(v))labels.emplace_back(t,v);
   }
   warmSort();
  }
 }
 logline(L"labels="+std::to_wstring(labels.size())+(zh?L" zh":L" other")+(sc?L" font OK":L" no font"));
 for(auto& [t,v]:labels){auto u=fold(v);if(u==L"SETTINGS"||u==L"PRESS ANY BUTTON"||u==L"PRESS ANY KEY"){if(!cn&&path(t).find(L"/MainOptions")!=S::npos)zh=false;}
 if(!zh||!sc)continue;
 if(chinese(v)&&v!=L"按任意键")continue;
 if(!room.count(u)&&!entities.count(u)&&!workshop.count(u)&&!settings.count(u)&&u.rfind(L"BEST TIME:",0)&&u.rfind(L"LEVEL #",0)&&u.rfind(L"GAME OF ",0))continue;
 auto p=path(t);auto to=translated(v,p);if(to.empty()||to==v)continue;
 if(call(getFont,t)!=sc)call(putFont,t,sc);
 if(bestFit&&minSize&&maxSize&&sizeM){auto fs=call(sizeM,t);if(fs){int n=*(int*)object_unbox(fs);if(n>=12&&n<=100){int low=(std::max)(10,n*2/3);bool yes=true;call(maxSize,t,&n);call(minSize,t,&low);call(bestFit,t,&yes);}}}
 call(putText,t,string_new_utf16(to.data(),(int)to.size()));logline(p+L" -> "+(u.rfind(L"GAME OF ",0)==0?S(L"房间默认名"):to));}
}
void CALLBACK timer(HWND,UINT,UINT_PTR id,DWORD){if(busy||id!=timerId)return;busy=true;try{tick();}catch(...){KillTimer(NULL,timerId);timerId=0;}busy=false;}
}
extern "C" __declspec(dllexport) void UnityPluginLoad(void*){logline(L"ITB Chinese UI loaded");timerId=SetTimer(NULL,0,16,timer);}
extern "C" __declspec(dllexport) void UnityPluginUnload(){if(timerId)KillTimer(NULL,timerId);timerId=0;tools::release();light6::current={};}
