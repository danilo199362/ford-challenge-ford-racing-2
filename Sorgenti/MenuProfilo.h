/* Native front-end widgets retain their own captions, artwork, layout and actions. */
static int fePage=-1,localMenus,hasPilot,trophyPage;
static wchar_t multiplayerLabels[3][64];
static int haveLabels;
static DWORD getProp(DWORD w,DWORD table){
    if(!w)return 0;
    DWORD fn=U(table+4*U(w)),v;
    __asm {mov eax,w}
    __asm {call fn}
    __asm {mov v,eax}
    return v;
}
static DWORD findWidget(DWORD root,const wchar_t *id){
    if(!root)return 0;
    DWORD result;
    __asm {mov eax,root}
    __asm {mov edx,id}
    __asm {mov ecx,458ed0h}
    __asm {call ecx}
    __asm {mov result,eax}
    return result;
}
static void positionX(DWORD w,float x){
    DWORD fn=U(0x77bb50+4*U(w));
    __asm {push x}
    __asm {mov eax,w}
    __asm {call fn}
}
static void colour(DWORD w,DWORD table,int r,int g,int b,int a){
    DWORD fn=U(table+4*U(w));
    __asm {push a}
    __asm {mov eax,w}
    __asm {mov edx,r}
    __asm {mov ebx,g}
    __asm {mov ecx,b}
    __asm {call fn}
}
static void links(DWORD *row,int n){
    for(int i=0;i<n;i++)if(row[i]&&U(row[i]+4)){
        DWORD data=U(row[i]+4);
        U(data+0x194)=row[(i+n-1)%n];U(data+0x198)=row[(i+1)%n];
    }
}
/* FR2 interpolates the theme glow from the focused button's text colours.
   Its disc uses a separate texture tint. Keep the two channels independent. */
static const DWORD discGet[]={0x77a118,0x779ed8,0x77a0f4,0x77a064};
static const DWORD discSet[]={0x77a1a8,0x77a13c,0x77a160,0x779f68};
static const DWORD textGet[]={0x77ab28,0x77abb8,0x77a9e4,0x77a930};
static const DWORD textSet[]={0x77aa50,0x77ab4c,0x77a8a0,0x77a954};
static BYTE themeBrightness[THEMES];
static void applyTint(DWORD w,DWORD setter,DWORD rgba,int brightness){
    colour(w,setter,((rgba>>16)&255)*brightness/255,((rgba>>8)&255)*brightness/255,
           (rgba&255)*brightness/255,rgba>>24);
}
static void styleThemes(DWORD *row){
    DWORD disc[4],text[4];
    for(int k=0;k<4;k++){disc[k]=getProp(row[0],discGet[k]);text[k]=getProp(row[0],textGet[k]);}
    for(int i=0;i<THEMES;i++){
        int id=i<7?(int)getProp(row[i],0x779d44):i+1,open=0;
        if(id<1||id>THEMES)continue;
        for(int e=0;e<NR;e++)if(eventThemes[e]==originalThemes[id]&&boardPilot&&openRace(&unlock,e)){open=1;break;}
        themeBrightness[i]=idleDiscBrightness(originalThemes[id],open);
        for(int k=0;k<4;k++){
            if(!open||i>=7)applyTint(row[i],discSet[k],disc[k],themeBrightness[i]);
            if(i>=7)applyTint(row[i],textSet[k],text[k],255);
        }
    }
}
static DWORD lastLit;static DWORD litSince;static int lastShade=-1;
static void pulseTheme(void){
    DWORD focus=U(0x52c730);int index=0;
    while(index<EXTRA_THEMES&&extraButtons[index]!=focus)index++;
    DWORD selected=(focus&&index<EXTRA_THEMES)?focus:0;
    if(lastLit!=selected){
        for(int i=0;lastLit&&i<EXTRA_THEMES;i++)if(lastLit==extraButtons[i]){
            int v=themeBrightness[i+7];for(int k=0;k<4;k++)colour(lastLit,discSet[k],v,v,v,255);
        }
        lastLit=selected;litSince=GetTickCount();lastShade=-1;
    }
    if(!selected)return;
    unsigned t=(GetTickCount()-litSince)%2000;
    double phase=(t<=1000?t:2000-t)/1000.0;
    int shade=(int)(255*phase*phase*(3-2*phase));
    if(lastShade==shade)return;lastShade=shade;
    int v=themeBrightness[index+7];
    int r=v+(255-v)*shade/255,g=v+(239-v)*shade/255,b=v+(104-v)*shade/255;
    for(int k=0;k<4;k++)colour(selected,discSet[k],r,g,b,255);
}
typedef DWORD (__cdecl *NewWidget)(int,...);
static DWORD themeStrip[THEMES];
static void scrollThemes(int shown){
    int start=shown<=8?0:8;
    for(int i=0;i<THEMES;i++)if(themeStrip[i]){
        float x=i>=start&&i<start+8?.065f+.115f*(i-start):-2.f;
        positionX(themeStrip[i],x);
    }
}
static void setupThemes(void){
    if(!browser.board)return;
    DWORD *row=themeStrip,parent=widget(L"GROUPWINDOW");
    if(!parent)return;
    for(int i=0;i<7;i++){
        wchar_t name[12];swprintf_s(name,12,L"BUTTON%d",i+1);
        row[i]=widget(name);if(!row[i])return;
    }
    for(int i=0;i<EXTRA_THEMES;i++){
        if(!extraButtons[i]){
            extraButtons[i]=((NewWidget)0x45be50)(3,0x44,parent,0x3b,i?2:3,
                0x7a,-2.0,.25,0x7d,.081,.108,
                0x21,0x479c60,0x2f,0x4794f0,9,1,0xa,255,255,255,255,0x6b,1,0x18);
        }
        row[i+7]=extraButtons[i];if(!row[i+7])return;
        property(row[i+7],0x77b008,getImage(themeArt[7+i]));
    }
    styleThemes(row);
    scrollThemes(browser.theme);
    links(row,THEMES);
}
__declspec(naked) static void themesHook(void){
    __asm {pushad}
    __asm {call setupThemes}
    __asm {popad}
    __asm {push 46cd40h}
    __asm {ret}
}
static void clearThemes(void){
    lastLit=0;lastShade=-1;
    memset(extraButtons,0,sizeof extraButtons);memset(themeStrip,0,sizeof themeStrip);
}
__declspec(naked) static void newChallenge(void){
    __asm {pushad}
    __asm {call clearThemes}
    __asm {popad}
    __asm {push 458f50h}
    __asm {ret}
}
__declspec(naked) static void currentTheme(void){
    __asm {cmp browser.board,0}
    __asm {je native}
    __asm {cmp themeButton,0}
    __asm {je native}
    __asm {cmp browser.theme,8}
    __asm {jl ordinary}
    __asm {mov eax,themeButton}
    __asm {ret}
    __asm {ordinary: mov eax,ds:[52c9a4h]}
    __asm {native: push 458e60h}
    __asm {ret}
}
static int themeWon(int id){return hasPilot&&id>=1&&id<=7&&unlock.theme[originalThemes[id]];}
#define VALUE_HOOK(name,fn,native,condition) __declspec(naked) static void name(void){ \
    __asm cmp condition,0 __asm je original __asm pushad __asm push eax \
    __asm call fn __asm add esp,4 __asm mov [esp+28],eax __asm popad __asm ret \
    __asm original: __asm push native __asm ret }
VALUE_HOOK(shieldHook,themeWon,4e02f0h,addon)
/* Primary trophies and the final medal are projections of the active career.
   The original save remains usable when the add-on is uninstalled. */
static int primaryTrophy(int id){
    if(!hasPilot||!usable)return 0;
    switch(id){
    case 1:return unlock.challengeTrophy;
    case 2:return unlock.collectionTrophy;
    case 3:return unlock.legend;
    default:return 0;
    }
}
VALUE_HOOK(primaryTrophyHook,primaryTrophy,4e02d0h,addon)
static int displayedRank(int native){
    if(!hasPilot||!usable)return native;
    return careerRank(&unlock);
}
static const DWORD nativeRank=0x472430,nativeRecalculateRank=0x4733f0;
#define RANK_HOOK(name,target) __declspec(naked) static void name(void){ \
    __asm call dword ptr [target] __asm pushad __asm push eax __asm call displayedRank \
    __asm add esp,4 __asm mov [esp+28],eax __asm popad __asm ret }
RANK_HOOK(careerRankHook,nativeRank)
RANK_HOOK(recalculateRankHook,nativeRecalculateRank)

/* The final grade has no progress bar. At the preceding grade the
   percentage must not round to 100 while a final requirement is pending. */
static float activeRankPercent(void){return careerRankPercent(&unlock);}
__declspec(naked) static void rankPercentHook(void){
    __asm {cmp hasPilot,0}
    __asm {je native}
    __asm {cmp usable,0}
    __asm {je native}
    __asm {pushad}
    __asm {call activeRankPercent}
    __asm {popad}
    __asm {ret}
    __asm {native: push 4731c0h}
    __asm {ret}
}

/* The stock result queue would otherwise announce the three original trophies
   independently of the campaign. The career sends its own per-pilot notices. */
static int alreadyAnnounced(int id){(void)id;return 1;}
VALUE_HOOK(skipStockTrophy,alreadyAnnounced,4e02d0h,usable)
static int extraAwards(void){return pageCount(trophyPage);}
static DWORD awardRowImage(int idx){
    char path[40];
    awardPath(trophyPage,idx,path,sizeof path);
    return getImage(path);
}
static int awardWon(int idx){
    if(!hasPilot||!usable)return 0;
    if(trophyPage==SeriesShields)return unlock.awards.seriesWins[idx]==TokensPerSeries;
    if(trophyPage<FirstCups)return tokenWon(&progress,idx,trophyPage-FirstTokens);
    return cupComplete(&unlock.awards,cupIndex(trophyPage,idx));
}
static void awardTint(DWORD w,int won){
    if(!w)return;
    int v=won?255:125;colour(w,0x77a1cc,v,v,v,255);colour(w,0x779f20,v,v,v,255);
}
static DWORD savedLeft[8],savedRight[8];
static DWORD awardButton(int i){return U(0x77f9d0+i*4);}
static void leaveAwards(int count){
    for(int i=0;i<8;i++){
        DWORD w=awardButton(i);
        U(U(w+4)+0x194)=savedLeft[i];U(U(w+4)+0x198)=savedRight[i];
        if(i<count)property(w,0x77b008,0);
    }
    property(U(0x77f9f8),0x77b008,0);
}
static void trophyGroup(DWORD button,DWORD event){
    int group=U(0x52cbac);
    if(group<1||group>4)return;
    int previousCount=extraAwards(),dir=event?U(event):0;
    if(previousCount)leaveAwards(previousCount);
    DWORD routed=event;
    if(stepCareerPage(&trophyPage,group,dir)){
        routed=0;
        __asm {mov eax,6}
        __asm {mov ecx,4d02b0h}
        __asm {call ecx}
    }
    __asm {mov eax,button}
    __asm {mov edx,routed}
    __asm {call dword ptr [expGroup]}
    trophyPage=resumeCareerPage(trophyPage,group,dir,U(0x52cbac));
    if(extraAwards()){
        static wchar_t title[72];
        if(trophyPage==SeriesShields)wcscpy_s(title,72,fcText(L"SCUDETTI FORD RACING 3"));
        else if(trophyPage<FirstCups)swprintf_s(title,72,fcText(L"GETTONI FORD CHALLENGE  %d/4"),trophyPage-FirstTokens+1);
        else swprintf_s(title,72,fcText(L"COPPE COMPETIZIONE FORD  %d/2"),trophyPage-FirstCups+1);
        literalCaption(U(0x77fa04),title);
    }
    int n=extraAwards();
    if(!n)return;
    DWORD row[8];
    for(int i=0;i<8;i++){
        row[i]=awardButton(i);
        DWORD data=U(row[i]+4);
        savedLeft[i]=U(data+0x194);savedRight[i]=U(data+0x198);
        property(row[i],0x779cd8,i<n);
        if(i<n){
            property(row[i],0x779d68,i+1);
            property(row[i],0x77b008,awardRowImage(i));
            awardTint(row[i],awardWon(i));
        }
    }
    positionX(U(0x77f9f4),(8-n)*(*(float*)0x50197c)*(*(float*)0x501980));
    links(row,n);
}
__declspec(naked) static void trophyGroupHook(void){
    __asm {cmp addon,0}
    __asm {je original}
    __asm {pushad}
    __asm {push edx}
    __asm {push eax}
    __asm {call trophyGroup}
    __asm {add esp,8}
    __asm {popad}
    __asm {ret}
    __asm {original: jmp dword ptr [expGroup]}
}
static void trophyFocus(DWORD w){
    int i=0,n=extraAwards();
    while(i<n&&awardButton(i)!=w)i++;
    if(i==n)return;
    DWORD root=U(0x52cba8);
    static wchar_t title[96],description[224];
    const wchar_t *name=title;
    if(trophyPage>=SeriesShields&&trophyPage<FirstCups){
        seriesCaption(hasPilot&&usable?&progress:NULL,i,trophyPage,title,ARRAYSIZE(title),
                      description,ARRAYSIZE(description));
    }else{
        int index=cupIndex(trophyPage,i);
        const Competition *cup=&competitions[index];
        name=fcText(cup->title);
        const wchar_t *group=cup->carGroup==3?fcText(L"tutti i fuoristrada"):
            cup->carGroup==1?fcText(L"tutte le Classic"):fcText(themes[cup->theme]);
        swprintf_s(description,224,cup->carGroup?fcText(L"Vinci a Medio o Difficile con %ls. Prove %d/%d."):
            fcText(L"Completa %ls a Medio o Difficile. Prove %d/%d."),
            group,hasPilot?unlock.awards.cupWins[index]:0,unlock.awards.cupSize[index]);
    }
    literalCaption(findWidget(root,L"TROPHYNAME"),name);
    literalCaption(findWidget(root,L"TROPHYDESC"),description);
    DWORD big=U(0x77f9f8);
    char path[40];
    awardDetail(trophyPage,i,path,sizeof path);
    DWORD art=getImage(path);
    property(big,0x77b008,art?art:awardRowImage(i));
    property(findWidget(root,L"TROPHYDESC"),0x779cd8,1);
    awardTint(big,awardWon(i));
}
static DWORD nativeFocus=0x488990;
__declspec(naked) static void trophyFocusHook(void){
    __asm {cmp edx,0}
    __asm {jne ordinary}
    __asm {pushad}
    __asm {call extraAwards}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz ordinary}
    __asm {pushad}
    __asm {call dword ptr [nativeFocus]}
    __asm {push dword ptr [esp+28]}
    __asm {call trophyFocus}
    __asm {add esp,4}
    __asm {popad}
    __asm {ret}
    __asm {ordinary: jmp dword ptr [expFocus]}
}
static int modeByOrdinal(int ordinal){
    DWORD head=U(0x52fa24);
    for(DWORD n=head?U(head+8):0;n;n=U(n+12))if((int)U(n)==ordinal){
        for(int m=0;m<8;m++)if(!_stricmp((const char*)nodeData(n),grammar[m]))return m;
        break;
    }
    return -1;
}
static int modeEnabled(int id){
    return modeAllowed(hasPilot&&usable?&unlock:NULL,modeByOrdinal(id));
}
/* If a confirm arrives before the first tint pass, reject it even if
   Racing (the shared donor) or the last selection was available. */
static int rejectedMode;
static int confirmingMode(int id){
    int reject=rejectedMode;rejectedMode=0;
    return !reject&&canConfirm(hasPilot&&usable?&unlock:NULL,modeByOrdinal(id),activeExtra());
}
VALUE_HOOK(modeHook,modeEnabled,4e0160h,localMenus)
VALUE_HOOK(modeConfirmHook,confirmingMode,4e0160h,localMenus)
static int carIndex(DWORD data){
    if(!data)return -1;
    DWORD head=U(0x52f8b8),n=head?U(head+8):0;
    for(int i=0;n&&i<35;i++,n=U(n+12))if(nodeData(n)==data||n+16==data)return i;
    if(!expansion||!expansion(63,(void*)data))return -1;
    DWORD body=U(data+0x174);
    if(body)for(int i=35;i<NC;i++)if(!_stricmp((char*)(body+0x58),cars[i].id))return i;
    return -1;
}
static int garageLevel(DWORD data,int ordinal){
    int i=carIndex(data);
    /* Unaligned legacy FR2 nodes may have more than 16 bytes of header. */
    if(i<0)for(int j=0;j<35;j++){
        DWORD n=nativeNode(j);if(n&&U(n)==ordinal){i=j;break;}
    }
    return i>=0&&hasPilot?unlock.car[i]:0;
}
static DWORD oldGarage[7];
#define GARAGE_HOOK(name,offset,...) __declspec(naked) static void name(void){ \
    __asm cmp localMenus,0 __asm je original __asm pushad __asm push eax \
    __VA_ARGS__ __asm push eax __asm call garageLevel __asm add esp,8 __asm mov [esp+28],eax __asm popad __asm ret \
    __asm original: __asm jmp dword ptr oldGarage[offset] }
GARAGE_HOOK(garage0,0,__asm mov eax,ecx)
GARAGE_HOOK(garage1,4,__asm lea eax,[edx+16])
GARAGE_HOOK(garage2,8,__asm lea eax,[edx+16])
GARAGE_HOOK(garage3,12,__asm mov eax,esi)
GARAGE_HOOK(garage4,16,__asm mov eax,[ebp-20] __asm add eax,16)
GARAGE_HOOK(garage5,20,__asm mov eax,edx)
GARAGE_HOOK(garage6,24,__asm lea eax,[edi+16])
static int layoutId(int course,int *reverse){
    for(int i=16;i<NT;i++){
        int idx=tracks[i].course;
        if(idx==course){*reverse=0;return i;}
        if(idx!=19&&idx!=20&&idx+1==course){*reverse=1;return i;}
    }return -1;
}
static int trackFromNode(DWORD n){
    if(!n)return -1;DWORD d=nodeData(n);
    for(int i=0;i<16;i++)if(!_stricmp((char*)d,tracks[i].id)||!_stricmp((char*)(d+0x15),trackArt[i]))return i;
    return -1;
}
static int trackLevel(int ordinal){
    DWORD head=U(0x52feb8);for(DWORD n=head?U(head+8):0;n;n=U(n+12)){
        if((int)U(n)!=ordinal)continue;
        int i=trackFromNode(n);return hasPilot&&i>=0&&(unlock.layout[i][0]||unlock.layout[i][1]);
    }return 0;
}
VALUE_HOOK(trackHook,trackLevel,4e0280h,localMenus)
/* The optional All Tracks module unlocks the same five queries in memory.
   Preserve that rule outside the profile menus. */
__declspec(naked) static void allTracksProfileHook(void){
    __asm {cmp localMenus,0}
    __asm {jne career}
    __asm {mov eax,1}
    __asm {ret}
    __asm {career: jmp trackHook}
}
static int profileHooks(void){
    DWORD sites[]={
        0x477b0d,0x477d74,0x4784a1,0x478721,0x478cc0,0x478d9f,0x4789fd,
        0x487cd3,0x487d07,(DWORD)(addon+0x71a93),(DWORD)(addon+0x71ab3),(DWORD)(addon+0x71b33)
    };
    void *targets[ARRAYSIZE(sites)]={garage0,garage1,garage2,garage3,garage4,garage5,garage6};
    for(int i=0;i<ARRAYSIZE(sites);i++){
        DWORD at=sites[i],operand=U(at+1);
        BYTE opcode=*(BYTE*)at;
        if(i<ARRAYSIZE(oldGarage)){
            DWORD dest=at+5+operand;
            if(opcode!=0xe8||dest!=(DWORD)(addon+0x77000+i*64))return 0;
            oldGarage[i]=dest;
        }else if(opcode==0xe8&&at+5+operand==0x4e0280)targets[i]=trackHook;
        else if(opcode==0xb8&&operand==1)targets[i]=allTracksProfileHook;
        else return 0;
    }
    DWORD old[ARRAYSIZE(sites)],tmp;
    int count=0;
    for(;count<ARRAYSIZE(sites);count++)
        if(!VirtualProtect((void*)sites[count],5,PAGE_EXECUTE_READWRITE,&old[count]))break;
    if(count==ARRAYSIZE(sites)){
        for(int i=0;i<count;i++){
            *(BYTE*)sites[i]=0xe8;U(sites[i]+1)=(DWORD)targets[i]-sites[i]-5;
        }
        FlushInstructionCache(GetCurrentProcess(),NULL,0);
    }
    for(int i=count-1;i>=0;i--)VirtualProtect((void*)sites[i],5,old[i],&tmp);
    return count==ARRAYSIZE(sites);
}

/* Called once when the native driver summary fills its two list boxes. */
enum { NC_FOR_ASM=NC };
static CollectionCounts summaryCounts;
static void refreshSummaryCounts(void){
    if(currentPilot())summaryCounts=collectionCounts(&unlock);
    else memset(&summaryCounts,0,sizeof summaryCounts);
}
__declspec(naked) static int summaryCarTotal(void){
    __asm {pushad}
    __asm {call refreshSummaryCounts}
    __asm {popad}
    __asm {mov eax,NC_FOR_ASM}
    __asm {ret}
}
static int summaryModeTotal(void){return NM;}
static int summaryTrackTotal(void){return SummaryLayouts;}
static int summaryTrophyTotal(void){return TrophyTotal;}
static int summaryTrophies(void){return hasPilot&&usable?trophyCount(&progress,&unlock):0;}
__declspec(naked) static void summaryTrophiesHook(void){
    __asm {pushad}
    __asm {call summaryTrophies}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
}
static float trophyPercent(void){return 100.0f*summaryTrophies()/TrophyTotal;}
__declspec(naked) static void trophyPercentHook(void){
    __asm {pushad}
    __asm {call trophyPercent}
    __asm {popad}
    __asm {ret}
}
static int summaryCars(void){return summaryCounts.cars;}
static int summaryTracks(void){return summaryCounts.layouts;}
static int summaryModes(void){return summaryCounts.modes;}
static float summaryPercent(int trophies,int total){
    return collectionPercent(summaryCounts,trophies,total);
}
/* EBP belongs to the native summary callback. Its two trophy counts
   are the same values the original UI has just formatted for display. */
__declspec(naked) static void summaryPercentHook(void){
    __asm {pushad}
    __asm {push dword ptr [ebp-34h]}
    __asm {push dword ptr [ebp-30h]}
    __asm {call summaryPercent}
    __asm {add esp,8}
    __asm {popad}
    __asm {ret}
}
