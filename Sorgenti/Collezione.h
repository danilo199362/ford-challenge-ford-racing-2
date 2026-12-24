/* Keep buttons alive and focusable for inspection. Replace only their activation
   callback while locked and restore the exact callback when the item changes. */
typedef struct {DWORD w,click,colors[4];} Gate;
static Gate modeGates[4],trackGates[3],mpGates[2];
__declspec(naked) static void lockedClick(void){
    __asm {mov dword ptr ds:[52c72ch],7}
    __asm {ret}
}
/* A locked multiplayer text button must consume activation before the
   stock control draws its pressed caption. Keep the normal focus path. */
static DWORD heldLockedButton;
static int lockedMultiplayerInput(DWORD w,DWORD down){
    if(mpPage!=1||(w!=mpGates[0].w&&w!=mpGates[1].w)||
       !U(w+4)||U(U(w+4)+0xec)!=(DWORD)lockedClick){
        heldLockedButton=0;
        return -1;
    }
    if(down!=1){heldLockedButton=0;return 0;}
    if(w==heldLockedButton)return 0;
    heldLockedButton=w;
    U(0x52c72c)=7;
    return 1;
}
__declspec(naked) static void multiplayerButtonInput(void){
    __asm {pushad}
    __asm {push edx}
    __asm {push eax}
    __asm {call lockedMultiplayerInput}
    __asm {add esp,8}
    __asm {cmp eax,-1}
    __asm {je native}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {native: popad}
    __asm {push 460ca0h}
    __asm {ret}
}
static void gateButton(Gate *g,DWORD w,int open,int text){
    if(!w||!U(w+4))return;
    DWORD current=getProp(w,0x77a750);
    if(!current)return;
    static const DWORD setters[2][4]={{0x77a1a8,0x77a13c,0x77a160,0x779f68},{0x77aa50,0x77ab4c,0x77a8a0,0x77a954}};
    static const DWORD getters[2][4]={{0x77a118,0x779ed8,0x77a0f4,0x77a064},{0x77ab28,0x77abb8,0x77a9e4,0x77a930}};
    if(current!=(DWORD)lockedClick){
        if(open)return;
        if(text){
            void *volatile *entry=(void *volatile *)(0x77a6c0+4*U(w));
            InterlockedCompareExchangePointer(entry,multiplayerButtonInput,(void*)0x460ca0);
        }
        g->w=w;g->click=current;
        for(int i=0;i<4;i++)g->colors[i]=getProp(w,getters[text][i]);
        property(w,0x77a72c,(DWORD)lockedClick);
    }else if(g->w!=w||!g->click)return;
    for(int i=0;i<4;i++){
        DWORD c=g->colors[i];int v=text?(i<2?124:152):(i<2?96:128);
        colour(w,setters[text][i],open?(c>>16)&255:v,open?(c>>8)&255:v,open?c&255:v,c>>24);
    }
    if(open){property(w,0x77a72c,g->click);g->w=g->click=0;}
}
static int chosenTrack=-1,chosenMode=-1,chosenCars[2]={-1,-1},collectionSeats,collecting;
static void setOnlyDirection(int t){
    if(t>=0&&!!unlock.layout[t][0]!=!!unlock.layout[t][1])
        U(addon+0x1f08)=!!unlock.layout[t][1];
}
/* Patch 25.94 represents Hard and Super Hard by the same level (3),
   plus a separate switch. Use FR2's original three-level navigation
   until the active pilot earns the extra position. */
static DWORD patchSelector;
static int expertAllowed(void){return hasPilot&&usable&&unlock.expert;}
__declspec(naked) static void difficultySelector(void){
    __asm {pushad}
    __asm {call expertAllowed}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jnz unlocked}
    __asm {mov edi,[eax]}
    __asm {cmp edi,3}
    __asm {push 48542eh}
    __asm {ret}
    __asm {unlocked: jmp dword ptr [patchSelector]}
}
static int bindSelector(void){
    DWORD at=0x485429,old,tmp;
    patchSelector=(DWORD)(addon+0x3700);
    if(*(BYTE*)at!=0xe9||at+5+U(at+1)!=patchSelector||
       memcmp(addon+0x3700,"\x8b\x38\xe8\x39\x05\x00\x00",7))return 0;
    if(!VirtualProtect((void*)at,5,PAGE_EXECUTE_READWRITE,&old))return 0;
    U(at+1)=(DWORD)difficultySelector-at-5;
    FlushInstructionCache(GetCurrentProcess(),(void*)at,5);
    VirtualProtect((void*)at,5,old,&tmp);
    return 1;
}
static void enforceDifficulty(void){
    /* Clear both the label and the pending race setting. Clients take
       the synchronized settings from the host, never from their menu. */
    if(!armed&&!expertAllowed()&&U(addon+0x1030)!=2){
        U(addon+0x1f24)=0;
        U(addon+0x1f28)=0;
    }
}
static int limitOptions(void){
    if(!hasPilot||!usable||chosenCars[0]<0||(collectionSeats==2&&chosenCars[1]<0))return 0;
    int second=collectionSeats==2?chosenCars[1]:-1;
    int level=vehicleLimit(&unlock,chosenCars[0],second);
    /* FR2 stores Hard and Super Hard in the same position. Refresh the
       ceiling even during a transition where the track table is absent. */
    if(level>0){
        DWORD cap=min(level,3);
        U(0x77f8f0)=cap;
        if(U(0x77f8f8)>cap)U(0x77f8f8)=cap;
    }
    if(chosenTrack<0||chosenMode<0)return 0;
    setOnlyDirection(chosenTrack);
    Race r=freeRace(chosenCars[0],chosenTrack,chosenMode,!!U(addon+0x1f08),collectionSeats==2);
    return available(&unlock,r,second);
}
/* Immediately before FR2 first draws the options, its stock lookup has
   just set a ceiling from the native profile. Read the confirmed seats
   used by FR2 itself (46cf10), not the last race or a highlighted card. */
static void enterOptions(void){
    if(!localMenus||!collecting||armed||!hasPilot||!usable)return;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||U(ctx+0x58)!=(DWORD)collectionSeats)return;
    for(int i=0;i<collectionSeats;i++){
        DWORD n=U(ctx+0xc28+i*4);
        int car=n?carIndex(nodeData(n)):-1;
        if(car>=0)chosenCars[i]=car;
    }
    enforceDifficulty();
    limitOptions();
}
__declspec(naked) static void initialOptionsHook(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {call enterOptions}
    __asm {popad}
    __asm {popfd}
    __asm {push 484ee0h}
    __asm {ret}
}
static void selectionTable(DWORD *args,int result){
    if(!localMenus||!collecting||armed||!args||result!=2||!args[2])return;
    DWORD *table=(DWORD*)args[2];if(table[0]!=args[0]||!table[1])return;
    if(args[0]==3||args[0]==21){
        int extra=activeExtra();chosenMode=extra>=1&&extra<=4?7+extra:table[21]?modeByOrdinal(U(table[21])):-1;
    }else if(args[0]==1){
        for(int i=0;i<2&&i<(int)table[1];i++)if(table[21+20*i])chosenCars[i]=carIndex(nodeData(table[21+20*i]));
    }else if(args[0]==43){
        DWORD ptr=U(addon+0x9008),base=(DWORD)(addon+0x8900);int d=0;
        chosenTrack=ptr>=base&&ptr<base+26*64?layoutId(1+(ptr-base)/64,&d):trackFromNode(table[21]);
        setOnlyDirection(chosenTrack);
    }
}
static void commitCourse(void){
    if(chosenTrack<0||chosenMode<0)return;
    int direction=!!U(addon+0x1f08),course=tracks[chosenTrack].course;
    Race r={0,chosenTrack,chosenMode,direction,0,0};
    if(course){int id=courseIndex(r);U(addon+0x9008)=(DWORD)(addon+0x8900+64*(id-1));}
    U(addon+0x1f10)=reverseLine(r)?engineMode(r):0;
}
static DWORD focusedRoot(void){
    DWORD w=U(0x52c730);
    for(int i=0;i<12&&w;i++){
        DWORD parent=getProp(w,0x77a25c);if(!parent||parent==w)break;w=parent;
    }
    return w;
}
static void tickMenus(int page){
    int state=U(0x52c838),changed=fePage!=page;
    if(page==45&&!changed&&(state==1||state==2)&&extraAwards()){
        leaveAwards(extraAwards());trophyPage=0;
    }
    if(fePage==45&&changed){trophyPage=0;releaseImages();}
    if(changed||mpPage!=1)heldLockedButton=0;
    fePage=page;
    localMenus=!armed&&!expansion(13,NULL);
    if(changed||state==3){
        rejectedMode=0;
        hasPilot=currentPilot();
    }
    if((page==3||page==21)&&localMenus&&(changed||state==3)){
        collecting=1;collectionSeats=page==3?1:2;
        chosenCars[0]=chosenCars[1]=chosenTrack=chosenMode=-1;
    }
    if(page==2||page==14||page==41){collecting=0;}
    DWORD wasExpert=U(addon+0x1f24);
    if(page==37)enforceDifficulty();
    if(state==2&&localMenus&&collecting){
        DWORD ctx=U(0x52c5d0);
        if(ctx){DWORD args[3]={page,state,ctx+0x80};selectionTable(args,2);}
    }
    if(state!=4)return;
    if((page==3||page==21)&&U(0x52c9ac)){
        for(int i=0;i<4;i++){
            DWORD w=i==3?U(addon+0x9e08):U(addon+0x1fbc+i*4);
            gateButton(&modeGates[i],w,!localMenus||modeAllowed(hasPilot&&usable?&unlock:NULL,8+i),0);
        }
    }
    if(page==43&&U(0x52cb94)){
        for(int i=0;i<3;i++){
            DWORD w=U(0x77f9a8+4*i);if(!w)continue;
            int reverse=0,idx=(int)U(addon+0x9460+4*i);
            int t=U(addon+0x9200)&&idx?layoutId(idx,&reverse):-1;
            /* Native cards already use their own availability colour and check. */
            gateButton(&trackGates[i],w,!localMenus||t<0||(hasPilot&&(unlock.layout[t][0]||unlock.layout[t][1])),0);
        }
    }
    if(page==37&&!armed){
        DWORD reverse=U(addon+0x1f08),diff=U(0x77f8f8),cap=U(0x77f8f0);
        if(localMenus&&collecting)limitOptions();
        if(wasExpert!=U(addon+0x1f24)||reverse!=U(addon+0x1f08)||diff!=U(0x77f8f8)||cap!=U(0x77f8f0)){
            __asm {mov ecx,484ee0h}
            __asm {call ecx}
        }
    }
    if(mpPage==1||mpGates[0].w||mpGates[1].w){
        DWORD root=focusedRoot(),first=findWidget(root,L"LAN1");
        if(first){gateButton(&mpGates[0],first,mpPage!=1||(hasPilot&&unlock.complete),1);
            gateButton(&mpGates[1],findWidget(root,L"LAN2"),mpPage!=1||(hasPilot&&unlock.allRewards),1);}
    }
}
