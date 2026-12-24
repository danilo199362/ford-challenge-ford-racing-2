/* Page 17 is FR2's own Ford Challenge briefing. Page 32 shares its widgets. */
static DWORD briefingEngineMode;
static int summaryLevel;
static void briefingSummary(DWORD root,int level){
    Race r=challengeRace(briefingEvent,level);
    summaryLevel=level;
    static const wchar_t *const objectives[NM]={
        L"Prendi la scia degli avversari prima che scada il tempo.",
        L"Attraversa le porte per guadagnare tempo.",
        L"Evita l'eliminazione e vinci la gara.",
        L"Segui la traiettoria e batti il tempo limite.",
        L"Taglia il traguardo per primo.",
        L"Raccogli i bonus e batti il tempo limite.",
        L"Completa la prova entro il tempo limite.",
        L"Batti gli sfidanti uno alla volta.",
        L"Usa il turbo per arrivare primo.",
        L"Esegui i sorpassi richiesti.",
        L"Cambia vettura durante la gara e arriva primo.",
        L"Accumula punti in derapata e taglia il traguardo con i punti richiesti prima che scada il tempo."
    };
    wchar_t text[256];
    if(r.mode==DriftMode)swprintf_s(text,256,L"%ls - %ls (%ls). %ls",
        cars[r.car].name,fcText(tracks[r.track].name),fcText(dirs[r.rev]),fcText(objectives[r.mode]));
    else swprintf_s(text,256,L"%ls - %ls (%ls). %d %ls, %d %ls. %ls",
        cars[r.car].name,fcText(tracks[r.track].name),fcText(dirs[r.rev]),
        r.laps,fcUnit(0,r.laps),r.bots,fcUnit(1,r.bots),fcText(objectives[r.mode]));
    property(findWidget(root,L"INSTRUCTIONS"),0x77aeac,(DWORD)text);
}
static void showBriefing(DWORD root){
    if(!getProp(root,0x779b28))return;
    Race r=races[briefingEvent];
    briefingEngineMode=engineMode(r);
    /* Expansion 3.1 uses this selector to localize the mode title and icon.
       Limit the preview to the native screen initialization. */
    DWORD oldMode=U(addon+0x9034);
    DWORD oldDrift=U(addon+0x9e04),oldRules=U(addon+0x9e0c);
    U(addon+0x9e04)=r.mode==DriftMode;
    if(r.mode==DriftMode)U(addon+0x9e0c)=expansion(317,NULL);
    U(addon+0x9034)=backingExtra(r);
    __asm {mov eax,root}
    __asm {mov ecx,480240h}
    __asm {call ecx}
    U(addon+0x9034)=oldMode;U(addon+0x9e04)=oldDrift;U(addon+0x9e0c)=oldRules;
    briefingSummary(root,U(0x77f7d0));
}
__declspec(naked) static void briefingShowHook(void){
    __asm {cmp briefingEvent,0}
    __asm {jl original}
    __asm {pushad}
    __asm {push eax}
    __asm {call showBriefing}
    __asm {add esp,4}
    __asm {popad}
    __asm {ret}
    __asm {original: push 480240h}
    __asm {ret}
}
/* Resolve the preview from this event before the race script is created. */
__declspec(naked) static void briefingContextHook(void){
    __asm {cmp briefingEvent,0}
    __asm {jl original}
    __asm {mov eax,1}
    __asm {ret}
    __asm {original: push 46ccc0h}
    __asm {ret}
}
__declspec(naked) static void briefingModeHook(void){
    __asm {cmp briefingEvent,0}
    __asm {jl original}
    __asm {mov eax,briefingEngineMode}
    __asm {ret}
    __asm {original: push 46cdd0h}
    __asm {ret}
}
__declspec(naked) static void briefingDifficultyHook(void){
    __asm {mov eax,470f70h}
    __asm {call eax}
    __asm {cmp briefingEvent,0}
    __asm {jl done}
    __asm {cmp eax,1}
    __asm {jge upper}
    __asm {mov eax,1}
    __asm {upper: cmp eax,3}
    __asm {jle done}
    __asm {mov eax,3}
    __asm {done: ret}
}
static void restoreBriefingSelection(void){
    int theme=briefingOrigin.theme;
    DWORD cat=0;
    if(theme>=8)cat=extraButtons[theme-8];
    else for(int i=1;i<=7&&!cat;i++){
        wchar_t name[12];swprintf_s(name,12,L"BUTTON%d",i);
        DWORD w=widget(name);
        if(w&&(int)getProp(w,0x779d44)==theme)cat=w;
    }
    if(!cat)return;
    browser=briefingOrigin;themeButton=cat;
    U(0x52c9a8)=getProp(cat,0x779d44);
    /* On Back, CHALL.UI has already opened the row and installed its
       Escape handler. Redraw it for the remembered category and page. */
    refresh();
    if(briefingRow<visibleCount){
        DWORD w=U(0x77f4d0+4*briefingRow);
        __asm {mov eax,w}
        __asm {mov ecx,475870h}
        __asm {call ecx}
    }
}
static int handleBriefing(void){
    int state=U(0x52c838);
    if(state==1){
        briefingEvent=-1;returnToMatrix=1;
        return 0; /* The native Back transition pops page 17. */
    }
    int level=U(0x77f7d0);
    if(state==4&&level!=summaryLevel&&level>=1&&level<=3)
        briefingSummary(U(0x52cab0),level);
    if(state!=2)return 0; /* Native show, keyboard, controller and focus. */
    if(level<1||level>3||!stage(challengeRace(briefingEvent,level),briefingEvent,-1,level)){
        U(0x52c838)=4;U(0x52c72c)=7;
        property(findWidget(U(0x52cab0),L"INSTRUCTIONS"),0x77aeac,
            (DWORD)(*statusLine?statusLine:fcText(L"Impossibile avviare la sfida.")));
        return 1;
    }
    __asm {mov eax,17}
    __asm {mov ecx,475e40h}
    __asm {call ecx}
    __asm {mov ecx,46ff20h}
    __asm {call ecx}
    briefingEvent=-1;returnToMatrix=0;
    transition(9,0,2);
    return 1;
}
