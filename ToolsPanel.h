// 制作：ChatGPT（Codex）｜任务：Ins 可拖动工具浮窗；窗口显隐不参与画面开关
#pragma once
#pragma comment(lib,"gdi32.lib")
namespace tools {
constexpr int W=448,H=478;
struct Page { const wchar_t* name; const wchar_t* heading; const wchar_t* sub; int lower[2],upper[2],defaults[2]; };
static constexpr Page pages[]={
    {L"通用调光",L"画面调节",L"对各关卡生效 · 仅本次运行",{75,-4},{250,16},{135,3}},
    {L"熄灯关",L"Level 6  专项",L"仅本关生效 · 可与通用调光叠加",{0,0},{6,6},{3,3}}
};
struct Settings {bool on=false,bypass=false;int a=0,b=0;};
static Settings defaults(int p){return {false,false,pages[p].defaults[0],pages[p].defaults[1]};}
static constexpr float intensities[]={.001f,.05f,.2f,.5f,1.f,3.f,6.f};
static Settings desired[]={defaults(0),defaults(1)},actual[]={defaults(0),defaults(1)};
static HWND panel=nullptr,owner=nullptr;
static int tab=0,drag=-1,hover=-1;static bool inSix=false,pending[2]{},closing=false,err[2]{},fallback=false;
static POINT offset{};static HINSTANCE module=nullptr;static const wchar_t cls[]=L"ITBZ.ToolsPanel.27432716";
static constexpr COLORREF bg=RGB(19,23,26),card=RGB(32,38,42),edge=RGB(58,67,71),gold=RGB(255,202,94),ink=RGB(241,242,232),dim=RGB(172,185,190),muted=RGB(116,127,132),aqua=RGB(118,223,188);
static int clip(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}
static void invalidate(){if(panel)InvalidateRect(panel,nullptr,FALSE);}
static void fill(HDC dc,int x,int y,int w,int h,COLORREF color,int curve=0){
    auto brush=CreateSolidBrush(color);auto old=SelectObject(dc,brush);auto pen=SelectObject(dc,GetStockObject(NULL_PEN));
    if(curve)RoundRect(dc,x,y,x+w+1,y+h+1,curve,curve);else {RECT r{x,y,x+w,y+h};FillRect(dc,&r,brush);}
    SelectObject(dc,old);SelectObject(dc,pen);DeleteObject(brush);
}
static void label(HDC dc,int x,int y,int w,int h,const wchar_t* val,int px=15,COLORREF color=ink,int weight=400,UINT align=DT_LEFT){
    auto font=CreateFontW(-px,0,0,0,weight,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Microsoft YaHei UI");
    auto old=SelectObject(dc,font);SetTextColor(dc,color);SetBkMode(dc,TRANSPARENT);RECT r{x,y,x+w,y+h};
    DrawTextW(dc,val,-1,&r,align|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);SelectObject(dc,old);DeleteObject(font);
}
static void toggle(HDC dc,int x,int y,bool on,bool available){
    fill(dc,x,y,48,26,!available?edge:on?gold:RGB(73,83,88),26);
    fill(dc,x+(on?25:3),y+3,20,20,available?(on?bg:ink):muted,20);
}
static bool usable(){return tab==0||inSix;}
static void paint(HDC dc){
    auto& p=pages[tab];auto& s=desired[tab];bool ok=usable();
    fill(dc,0,0,W,H,edge);fill(dc,1,1,W-2,H-2,bg);fill(dc,20,20,4,22,gold,3);
    label(dc,34,12,174,36,L"后室工具箱",20,ink,700);label(dc,215,14,165,32,L"INS  /  收起菜单",13,dim,400,DT_RIGHT);
    if(hover==0)fill(dc,397,13,32,32,edge,8);label(dc,397,11,32,34,L"×",23,ink,400,DT_CENTER);
    for(int i=0;i<2;i++){
        int x=20+i*206;fill(dc,x,61,202,38,tab==i?gold:hover==i+1?edge:card,9);
        label(dc,x,61,202,38,pages[i].name,15,tab==i?bg:ink,600,DT_CENTER);
        if(actual[i].on)fill(dc,x+176,77,7,7,tab==i?bg:aqua,7);
    }
    fill(dc,20,113,408,257,card,16);
    label(dc,38,126,237,30,p.heading,18,ink,650);label(dc,38,155,320,24,ok?p.sub:L"进入 Level 6 后可用",13,ok?dim:gold);
    label(dc,284,127,66,29,!ok?L"未进入":s.on?L"已开启":L"已关闭",13,ok&&s.on?aqua:dim,500,DT_RIGHT);toggle(dc,360,129,s.on,ok);
    fill(dc,38,189,372,1,edge);
    for(int i=0;i<2;i++){
        int y=201+63*i;bool allowed=ok&&!(tab==1&&i==0&&s.bypass);int value=i?s.b:s.a;
        const wchar_t* key=tab==0?(i?L"曝光补偿":L"伽马 · 中间调"): (i?L"手电强度":L"区域曝光");
        label(dc,38,y,206,24,key,15,allowed?ink:muted,500);wchar_t num[48]{};
        if(tab==0&&i==0)swprintf_s(num,L"%.2f",value*.01);
        else if(tab==0)swprintf_s(num,L"%+.2f EV",value*.25);
        else if(i==0)swprintf_s(num,L"+%d EV",value);
        else swprintf_s(num,L"%.3g",double(intensities[value]));
        label(dc,242,y,168,24,tab==1&&!i&&s.bypass?L"已停用":num,16,allowed?gold:muted,650,DT_RIGHT);
        int dx=356*(value-p.lower[i])/(p.upper[i]-p.lower[i]);
        fill(dc,46,y+38,356,4,edge,4);if(dx>0)fill(dc,46,y+38,dx,4,allowed?gold:muted,4);
        fill(dc,38+dx,y+32,16,16,allowed?ink:muted,16);
    }
    if(tab){label(dc,38,327,280,31,L"关闭本关两处区域压暗",14,ok?ink:muted);toggle(dc,360,330,s.bypass,ok);}
    else label(dc,38,324,379,36,L"伽马 1.00 和曝光 0 EV 为中性值",13,dim);
    const wchar_t* status=err[tab]?L"调节未生效，请等场景加载完成后重试":!ok?L"其他关卡请使用「通用调光」":pending[tab]?L"正在应用…":s.on?(tab&&fallback?L"曝光不可用，已改为关闭区域压暗":L"已生效 · 收起菜单后保留当前效果"):L"当前未启用 · 可先调节数值，再打开开关";
    label(dc,22,376,410,34,status,13,err[tab]?RGB(255,145,123):s.on?aqua:dim);
    fill(dc,20,418,196,40,hover==8?edge:card,10);label(dc,20,418,196,40,L"重置本页",15,ink,500,DT_CENTER);
    fill(dc,224,418,204,40,hover==9?RGB(255,218,140):gold,10);label(dc,224,418,204,40,L"全部恢复原样",15,bg,650,DT_CENTER);
}
static int hit(int x,int y){
    if(y<53)return x>=390?0:10;
    if(y>=60&&y<=101&&x>=20&&x<=428)return x<224?1:2;
    if(y>=418&&y<=458&&x>=20&&x<=428)return x<220?8:9;
    if(!usable())return -1;
    if(y>=120&&y<=179&&x>=270&&x<=421)return 3;
    if(x>=29&&x<=421){if(y>=224&&y<=258&&!(tab==1&&desired[1].bypass))return 4;
        if(y>=288&&y<=321)return 5;if(tab==1&&y>=325&&y<=362)return 6;}
    return -1;
}
static void change(int i){pending[i]=true;err[i]=false;invalidate();}
static void slide(int i,int x){auto& p=pages[tab];int n=p.lower[i]+((clip(x,46,402)-46)*(p.upper[i]-p.lower[i])+178)/356;
    int& v=i?desired[tab].b:desired[tab].a;if(n!=v){v=n;change(tab);}}
static void click(int id,int x){
    switch(id){case 0:closing=true;break;case 1:case 2:tab=id-1;break;
    case 3:desired[tab].on=!desired[tab].on;change(tab);break;
    case 4:case 5:slide(id-4,x);break;
    case 6:desired[1].bypass=!desired[1].bypass;change(1);break;
    case 8:desired[tab]=defaults(tab);change(tab);break;
    case 9:for(int i=0;i<2;i++){desired[i]=defaults(i);change(i);}break;}
    invalidate();
}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
    int x=short(LOWORD(l)),y=short(HIWORD(l));
    switch(m){
    case WM_PAINT:{PAINTSTRUCT ps{};auto dc=BeginPaint(h,&ps);auto buf=CreateCompatibleDC(dc);auto bmp=CreateCompatibleBitmap(dc,W,H);auto old=SelectObject(buf,bmp);paint(buf);BitBlt(dc,0,0,W,H,buf,0,0,SRCCOPY);SelectObject(buf,old);DeleteObject(bmp);DeleteDC(buf);EndPaint(h,&ps);return 0;}
    case WM_ERASEBKGND:return 1;
    case WM_CLOSE:closing=true;return 0;
    case WM_KEYDOWN:if(w==VK_ESCAPE)closing=true;return 0;
    case WM_LBUTTONDOWN:{int id=hit(x,y);if(id==4||id==5||id==10){drag=id;offset={x,y};SetCapture(h);}click(id,x);return 0;}
    case WM_LBUTTONUP:if(GetCapture()==h)ReleaseCapture();drag=-1;return 0;
    case WM_CAPTURECHANGED:drag=-1;return 0;
    case WM_MOUSEMOVE:{if(drag==10){POINT p{};GetCursorPos(&p);RECT r{};GetWindowRect(owner,&r);SetWindowPos(h,nullptr,clip(p.x-offset.x,r.left,r.right-W),clip(p.y-offset.y,r.top,r.bottom-H),0,0,SWP_NOZORDER|SWP_NOSIZE|SWP_NOACTIVATE);}
        else if(drag==4||drag==5)slide(drag-4,x);
        else{int id=hit(x,y);if(id!=hover){hover=id;invalidate();}}return 0;}
    case WM_SETCURSOR:{SetCursor(LoadCursor(nullptr,hover==10?IDC_SIZEALL:hover>=0?IDC_HAND:IDC_ARROW));return TRUE;}
    case WM_NCDESTROY:if(h==panel)panel=nullptr;break;
    }return DefWindowProcW(h,m,w,l);
}
static bool open(HWND game){
    if(panel)return true;
    if(!module)GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&proc),&module);
    WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.hInstance=module;wc.lpszClassName=cls;wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return false;
    owner=game;RECT r{};GetClientRect(game,&r);POINT p{(r.right-W)/2,(r.bottom-H)/2};ClientToScreen(game,&p);
    closing=false;drag=hover=-1;panel=CreateWindowExW(WS_EX_TOOLWINDOW,cls,L"后室工具箱",WS_POPUP,p.x,p.y,W,H,game,nullptr,module,nullptr);
    if(!panel)return false;ShowWindow(panel,SW_SHOW);SetForegroundWindow(panel);UpdateWindow(panel);return true;
}
static void closePanel(bool back){
    if(panel){if(GetCapture()==panel)ReleaseCapture();DestroyWindow(panel);}panel=nullptr;
    if(back&&owner&&IsWindow(owner))SetForegroundWindow(owner);owner=nullptr;closing=false;drag=hover=-1;
}
static void release(){closePanel(false);if(module)UnregisterClassW(cls,module);module=nullptr;}
}
