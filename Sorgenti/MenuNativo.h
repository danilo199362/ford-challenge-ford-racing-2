/* Bind the campaign to the game's category strip, car buttons, native focus
   animation, detail fields and lock icons. There is no drawing or key polling. */
#include "CatalogoMenu.h"
static Browser browser;
static int mpPage,boardPilot,visibleCount;
static int briefingEvent=-1,briefingRow,returnToMatrix;
static Browser briefingOrigin;
static DWORD themeButton,extraButtons[EXTRA_THEMES];
static Entry visible[8];
static __declspec(align(16)) BYTE cellNodes[8][0x180];
static DWORD cellList[4];
static const char *themeArt[]={"CHALL\\living","CHALL\\movie","CHALL\\svt","CHALL\\concept","CHALL\\custom","CHALL\\offroad","CHALL\\stock","CHALL\\F71C0","CHALL\\F71C1","CHALL\\F71C2","CHALL\\F71C3","CHALL\\F71C4","CHALL\\F71C5","CHALL\\F71C6","CHALL\\F71C7","CHALL\\F71C8"};
static DWORD widget(const wchar_t *name){
    DWORD root=U(0x52c9a4),w;if(!root)return 0;
    __asm {mov eax,root}
    __asm {mov edx,name}
    __asm {mov ecx,458e60h}
    __asm {call ecx}
    __asm {mov w,eax}
    return w;
}
static void property(DWORD w,DWORD table,DWORD value){
    if(!w)return;DWORD fn=U(table+4*U(w));
    __asm {mov eax,w}
    __asm {mov edx,value}
    __asm {call fn}
}
/* A positive localisation ID takes precedence over the widget's literal string. */
static void literalCaption(DWORD w,const wchar_t *text){
    property(w,0x77ae88,0);
    property(w,0x77aeac,(DWORD)text);
}
static void setText(const wchar_t *name,const wchar_t *value){literalCaption(widget(name),value);}
static int usableCell(Entry e){
    return entryAvailable(boardPilot&&usable?&unlock:NULL,e);
}
static int indexOfButton(DWORD w){
    for(int i=0;i<visibleCount;i++)if(U(0x77f4d0+4*i)==w)return i;
    return -1;
}
static void transition(int state,int page,int op){
    __asm {mov eax,state}
    __asm {mov edx,page}
    __asm {mov ebx,op}
    __asm {mov ecx,46cba0h}
    __asm {call ecx}
}
static void closeNative(int toBriefing){
    for(int i=0;i<8;i++)property(U(0x77f4d0+4*i),0x77b008,0);
    for(int i=0;i<EXTRA_THEMES;i++)if(extraButtons[i])property(extraButtons[i],0x77b008,0);
    /* Exiting from the category strip has already removed the row handler. */
    DWORD keys=U(0x536010);
    if(keys&&U(keys)==0x479d10){
        __asm {mov eax,479d10h}
        __asm {mov edx,1}
        __asm {mov ecx,4012b0h}
        __asm {call ecx}
    }
    __asm {mov eax,2}
    __asm {mov ecx,475e40h}
    __asm {call ecx}
    browser.board=0;themeButton=0;
    if(toBriefing)transition(20,17,2);else transition(20,0,1);
}
static void scrollThemes(int shown);
static DWORD makeList(int theme,DWORD button){
    if(theme<1||theme>7)return (DWORD)cellList;
    /* Retry on category change if the selected pilot was still loading. */
    if(!boardPilot)boardPilot=currentPilot();
    int shown=theme;
    for(int i=0;button&&i<EXTRA_THEMES;i++)if(button==extraButtons[i]){shown=8+i;break;}
    scrollThemes(shown);
    if(shown!=browser.theme){browser.theme=shown;browser.page=0;}
    themeButton=button;
    Entry all[NR];int count=listEntries(shown,all);
    visibleCount=pageEntries(all,count,browser.page,visible);
    cellList[1]=visibleCount;cellList[2]=visibleCount?(DWORD)cellNodes[0]:0;
    for(int i=0;i<visibleCount;i++){
        BYTE *node=cellNodes[i];DWORD data=nodeData((DWORD)node);
        U(node+12)=i+1<visibleCount?(DWORD)cellNodes[i+1]:0;
        *(BYTE*)data=(BYTE)(i+1);U(data+0x148)=theme;
    }
    if(shown>ORIGINAL_THEMES||count>8){
        static wchar_t caption[100];
        themeCaption(shown,count,browser.page,caption,ARRAYSIZE(caption));
        literalCaption(widget(L"GROUPDESC"),caption);
    }
    return (DWORD)cellList;
}
/* Only this native matrix enumeration receives virtual rows. The game's
   global vehicle list and every race participant keep their real IDs. */
__declspec(naked) static void listHook(void){
    __asm {cmp browser.board,0}
    __asm {je original}
    __asm {pushad}
    __asm {push dword ptr [ebp-34h]}
    __asm {push dword ptr [ebp-30h]}
    __asm {call makeList}
    __asm {add esp,8}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {original: push 4d20b0h}
    __asm {ret}
}
static int cellOpen(int id){return id>=1&&id<=visibleCount&&usableCell(visible[id-1]);}
static int cellLevel(int id){
    if(id<1||id>visibleCount)return 0;
    Entry e=visible[id-1];
    if(e.kind==MORE){
        /* The native row sets every badge visible before asking for the medal. */
        property(U(0x77f4b0+4*(id-1)),0x779cd8,0);
        return 0;
    }
    return progress.won[e.id];
}
#define CELL_QUERY(name,fn,native) __declspec(naked) static void name(void){ \
    __asm cmp browser.board,0 __asm je original __asm pushad __asm push eax \
    __asm call fn __asm add esp,4 __asm mov [esp+28],eax __asm popad __asm ret \
    __asm original: __asm push native __asm ret }
CELL_QUERY(openHook,cellOpen,4e0140h)
CELL_QUERY(levelHook,cellLevel,4e0180h)
static DWORD stockPicture(int car){
    DWORD node=nativeNode(car);if(!node)return 0;int id=*(BYTE*)nodeData(node);DWORD result;
    __asm {mov eax,id}
    __asm {mov ecx,474580h}
    __asm {call ecx}
    __asm {mov result,eax}
    return result;
}
typedef struct {char path[96];DWORD texture;} ImageRef;
static ImageRef images[128];static int imageCount;
static DWORD getImage(const char *relative){
    char path[96];sprintf_s(path,sizeof path,"GRAPHICS\\GAME\\%s.dxg",relative);
    /* Keep one loader reference per image until the screen is closed. */
    for(int i=0;i<imageCount;i++)if(!_stricmp(images[i].path,path))return images[i].texture;
    if(imageCount>=sizeof images/sizeof *images||GetFileAttributesA(path)==INVALID_FILE_ATTRIBUTES)return 0;
    strcpy_s(strrchr(path,'.'),5,".PSD");DWORD result;
    __asm {lea eax,path}
    __asm {mov edx,1}
    __asm {mov ebx,2}
    __asm {mov ecx,422830h}
    __asm {call ecx}
    __asm {mov result,eax}
    if(result){strcpy_s(strrchr(path,'.'),5,".dxg");strcpy_s(images[imageCount].path,96,path);images[imageCount++].texture=result;}
    return result;
}
static void releaseImages(void){
    while(imageCount){
        DWORD texture=images[--imageCount].texture;
        for(DWORD q=U(0x5297dc);q;q=U(q+0x50))if(q==texture){
            __asm {mov eax,texture}
            __asm {mov ecx,424390h}
            __asm {call ecx}
            break;
        }
    }
}
static DWORD cellImage(int id){
    if(id<1||id>visibleCount)return 0;
    Entry e=visible[id-1];char name[64];
    switch(e.kind){
    case EVENT:{
        int car=races[e.id].car;
        if(car<35){DWORD native=stockPicture(car);if(native)return native;}
        sprintf_s(name,sizeof name,"MATRIX\\%s",matrixArt[car]);break;
    }
    case MORE:return getImage("smarrow");
    default:return 0;
    }return getImage(name);
}
CELL_QUERY(imageHook,cellImage,474580h)
static void colour(DWORD w,DWORD table,int r,int g,int b,int a);
static void details(DWORD w){
    int i=indexOfButton(w);if(i<0)return;
    Entry e=visible[i];
    int race=e.kind==EVENT,open=usableCell(e),award=race&&boardPilot?progress.won[e.id]:0;
    static DetailLines lines;
    if(race)eventLines(races[e.id],&lines);
    else{
        swprintf_s(lines.car,ARRAYSIZE(lines.car),fcText(L"VAI ALLA PAGINA %d"),e.id+1);
        lines.track[0]=lines.mode[0]=0;
    }
    setText(L"CARNAMETITLE",race?fcText(L"VEICOLO:"):fcText(L"PAGINA:"));
    setText(L"TRACKNAMETITLE",race?fcText(L"PISTA:"):L"");
    setText(L"CHALLTYPETITLE",race?fcText(L"MODALITÀ:"):L"");
    setText(L"LOCKEDTEXT",race&&!boardPilot?statusLine:L"");
    setText(L"CARNAME",lines.car);setText(L"TRACKNAME",lines.track);
    setText(L"CHALLTYPE",lines.mode);
    property(widget(L"TRACKNAMETITLE"),0x779cd8,race);
    property(widget(L"CHALLTYPETITLE"),0x779cd8,race);
    // Use the same short localized status IDs and grade colours as FR2's 479920.
    DWORD status=widget(L"STATUSTEXT");
    if(!race||!boardPilot)literalCaption(status,race?fcText(L"SCEGLI PILOTA"):L"");
    else property(status,0x77ae88,award?0x3a:open?0x3f:0x3b);
    DWORD icons[]={widget(L"LOCKEDICON"),widget(L"UNLOCKEDICON"),widget(L"COMPLETEDICON")};
    int active=award?2:open?1:0;
    for(int k=0;k<3;k++)if(icons[k]){
        property(icons[k],0x779cd8,race);
        if(!race)continue;
        DWORD tint=k!=active?0x805c5c5c:0xffffffff;
        if(k==2&&award>=1&&award<=3)tint=U(0x77f190+4*award);
        colour(icons[k],0x77a1cc,(tint>>16)&255,(tint>>8)&255,tint&255,tint>>24);
    }
}
static void focusCell(DWORD w){
    __asm {mov eax,w}
    __asm {mov ecx,47a0f0h}
    __asm {call ecx}
    details(w);
    DWORD glow=U(0x77f4f8);if(!glow)return;
    __asm {push 3eb33333h}
    __asm {push 3eb33333h}
    __asm {mov eax,glow}
    __asm {mov edx,w}
    __asm {mov ecx,474f20h}
    __asm {call ecx}
    __asm {mov eax,glow}
    __asm {mov ecx,474e40h}
    __asm {call ecx}
    __asm {mov eax,w}
    __asm {mov ecx,474e40h}
    __asm {call ecx}
}
static void refresh(void){
    DWORD cat=themeButton;if(!cat)return;
    __asm {mov eax,cat}
    __asm {mov ecx,4794f0h}
    __asm {call ecx}
    DWORD first=U(0x77f4d0);
    if(visibleCount&&first){
        __asm {mov eax,first}
        __asm {mov ecx,475870h}
        __asm {call ecx}
    }
}
static void selectCell(DWORD w){
    int i=indexOfButton(w);
    if(i<0||briefingEvent>=0)return;
    Entry e=visible[i];
    if(e.kind==MORE){browser.page=e.id;refresh();return;}
    if(!usableCell(e)){U(0x52c72c)=7;return;}
    briefingOrigin=browser;briefingRow=i;briefingEvent=e.id;
    /* Same spoken selection cue as FR2's original Challenge car callback. */
    __asm {mov eax,6}
    __asm {mov ecx,4d0680h}
    __asm {call ecx}
}
#define UI_CALLBACK(name,handler,native) __declspec(naked) static void name(void){ \
    __asm cmp browser.board,0 __asm je original __asm pushad __asm push eax \
    __asm call handler __asm add esp,4 __asm popad __asm ret \
    __asm original: __asm push native __asm ret }
UI_CALLBACK(focusHook,focusCell,479920h)
UI_CALLBACK(chooseHook,selectCell,479c90h)
