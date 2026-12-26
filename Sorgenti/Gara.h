#include "Avvisi.h"
static NewChallenges opened;
static NewAwards earnedNow;
static Notices40 prizes40;
static Race selectedRace;
static int eventId=-1,secondCar=-1,raceLevel=1,raceSlot=-1,armed,verified,claimed,configured;
static int levelBeforeWin=-1,modeBeforeWin=-1;
static RaceReward reward;
static const wchar_t *importedRewardName,*extraRewardName;
static wchar_t rewardGrades[64];
static RewardPage upgradePage39;
static void clearReward(void){
    memset(&upgradePage39,0,sizeof upgradePage39);
    levelBeforeWin=modeBeforeWin=-1;
    importedRewardName=extraRewardName=NULL;
    rewardGrades[0]=0;
    opened.count=0;
    prizes40.count=prizes40.next=0;
    memset(&earnedNow,0,sizeof earnedNow);
}
static void snapshotReward(int event){
    clearReward();
    if(event<0||event>=NR)return;
    captureOpen(&opened,&unlock);
    reward=eventReward(&unlock,event,raceLevel);
    levelBeforeWin=reward.oldCar;
    modeBeforeWin=reward.oldMode;
    if(reward.car>=35)importedRewardName=cars[reward.car].name;
    if(reward.mode>=8){
        unsigned lang=addon[0x1ff0];if(lang>5)lang=0;
        extraRewardName=reward.mode==DriftMode?fcText(modes[DriftMode]):(const wchar_t*)U(addon+0x6e48+12*lang+4*(reward.mode-8));
        if(!extraRewardName)extraRewardName=fcText(modes[reward.mode]);
    }
    const wchar_t *labels[]={(const wchar_t*)U(0x785990+4*0x1a0),
        (const wchar_t*)U(0x785990+4*0x1a3),(const wchar_t*)U(0x785990+4*0x1a1)};
    gradeCaption(rewardGrades,reward.level,labels);
}
static DWORD playerNode,oldCourse,oldRev,oldRevMode,oldExpert,oldExpertMode,oldLaps,oldBots;
static int oldExtra;
static char originalExtraSetting[32];
static char script[9];
static DWORD nodeData(DWORD n){return (n+31)&~15u;}
static DWORD nativeNode(int index){
    DWORD root=U(0x52f8b8);if(!root||index<0||index>=35)return 0;
    DWORD n=U(root+8);for(int i=0;n&&i<index;i++)n=U(n+12);
    return n;
}
static DWORD carNode(int index){
    if(index<35)return nativeNode(index);
    int group=cars[index].group;
    expansion(66,NULL);
    for(int page=0;page<(group==6?1:2);page++){
        DWORD n=expansion(60,(void*)(group==6?257:group));
        for(int i=0;n&&i<16;i++,n=expansion(61,(void*)n)){
            DWORD c=nodeData(n),body=U(c+0x174);
            if(body&&!_stricmp((const char*)(body+0x58),cars[index].id)&&expansion(63,(void*)c))return n;
        }
        if(!page&&group!=6)expansion(67,NULL);
    }
    return 0;
}
static int extraMode(Race r){return r.mode>=8?r.mode-7:0;}
/* Event 55 button 6 uses Overtake in solo and Turbo in split screen.
   Keep the logical reward separate from both internal race types. */
static int activeExtra(void){return U(addon+0x9e04)?4:(int)U(addon+0x9034);}
static int backingExtra(Race r){return r.mode==DriftMode?2:extraMode(r);}
static int courseIndex(Race r){int n=tracks[r.track].course;return n&&n!=19&&n!=20?n+r.rev:n;}
static int reverseLine(Race r){int n=tracks[r.track].course;return (!n||n==19||n==20)&&r.rev;}
static int stage(Race r,int idx,int second,int difficulty){
    if(idx>=0&&!challengeSurfaceAllowed(r))return 0;
    if(!currentPilot()||!addon||!expansion)return 0;
    int maxLevel=idx>=0?(openRace(&unlock,idx)?3+unlock.expert:0):available(&unlock,r,second);
    if(difficulty<1||difficulty>maxLevel)return 0;
    if(second>=0||!raceCard(script,idx,difficulty))return 0;
    char path[64];sprintf_s(path,sizeof path,"DATA\\ASCII\\GAMEPLAY\\%s.DAT",script);
    if(GetFileAttributesA(path)==INVALID_FILE_ATTRIBUTES){
        status(fcText(L"Scheda gara assente. Reinstalla Ford Challenge 0.8.40."));return 0;
    }
    selectedRace=r;eventId=idx;secondCar=second;raceLevel=difficulty;raceSlot=slot;
    clearReward();armed=1;claimed=verified=0;
    char line[128];sprintf_s(line,sizeof line,"FC%02d pilot=%d difficulty=%d car=%s track=%s rev=%d grid=%d",
        idx+1,raceSlot+1,raceLevel,cars[r.car].id,tracks[r.track].id,r.rev,r.bots+1+(second>=0));
    logLine(line);
    return 1;
}
static int ourRace(void){DWORD ctx=U(0x52c5d0);return armed&&ctx&&!strcmp((const char*)(ctx+0xc58),script);}
static void resetRace(void){
    if(configured){
        expansion(55,(void*)(oldExtra+2));
        WritePrivateProfileStringA("Game","Mode",*originalExtraSetting?originalExtraSetting:NULL,".\\Expansion.ini");
        U(addon+0x9008)=oldCourse;U(addon+0x1f08)=oldRev;U(addon+0x1f10)=oldRevMode;
        U(addon+0x1f24)=oldExpert;U(addon+0x1f28)=oldExpertMode;U(0x77f8f4)=oldLaps;U(0x77f8fc)=oldBots;
    }
    clearReward();armed=configured=verified=0;
}
static void setupModes(void){
    Race r=selectedRace;
    if(!configured){
        GetPrivateProfileStringA("Game","Mode","",originalExtraSetting,sizeof originalExtraSetting,".\\Expansion.ini");
        oldExtra=activeExtra();if(oldExtra<0||oldExtra>4)oldExtra=0;
        oldRev=U(addon+0x1f08);oldRevMode=U(addon+0x1f10);oldCourse=U(addon+0x9008);
        oldExpert=U(addon+0x1f24);oldExpertMode=U(addon+0x1f28);oldLaps=U(0x77f8f4);oldBots=U(0x77f8fc);configured=1;
    }
    char setting[16];GetPrivateProfileStringA("Game","Mode","",setting,16,".\\Expansion.ini");
    DWORD split=U(addon+0x1fac);
    if(r.mode==DriftMode)U(addon+0x1fac)=0;
    expansion(55,(void*)(extraMode(r)+2));
    U(addon+0x1fac)=split;
    WritePrivateProfileStringA("Game","Mode",*setting?setting:NULL,".\\Expansion.ini");
    DWORD tbl[82]={0};tbl[0]=37;tbl[1]=4;tbl[2]=39;tbl[21]=r.laps;tbl[22]=40;tbl[41]=r.bots;
    tbl[42]=41;tbl[61]=1;tbl[62]=26;tbl[81]=min(3,raceLevel);expansion(180,tbl);
    U(addon+0x9034)=backingExtra(r);U(0x77f8f4)=r.laps;U(0x77f8fc)=r.bots;
    int course=courseIndex(r);U(addon+0x9008)=course?(DWORD)(addon+0x8900+64*(course-1)):0;
    U(addon+0x1f08)=reverseLine(r);U(addon+0x1f10)=reverseLine(r)?engineMode(r):0;
    U(addon+0x1f24)=raceLevel==4;U(addon+0x1f28)=raceLevel==4?engineMode(r):0;
}
static int botIndex(int ordinal){
    int group=cars[selectedRace.car].group;
    if(group==5)return selectedRace.car;
    int choices[NC],n=0;
    for(int i=0;i<NC;i++)if(cars[i].group==group&&i!=selectedRace.car&&(eventId>=0||unlock.car[i]>=min(3,raceLevel)||unlock.expert&&unlock.car[i]))choices[n++]=i;
    return n?choices[(ordinal+(eventId<0?0:eventId))%n]:selectedRace.car;
}
static void __cdecl parsed(DWORD list){
    if(!ourRace())return;
    DWORD ctx=U(0x52c5d0),first=list?U(list+8):0;
    if(!first)return;
    Race r=selectedRace;DWORD grid=U(nodeData(first)+0x68);
    int humans=secondCar<0?1:2,b=0,h=0;
    if(!grid||U(grid+4)!=humans+r.bots)return;
    DWORD marker=nodeData(nativeNode(9));
    for(DWORD n=U(grid+8);n;n=U(n+12)){
        DWORD item=nodeData(n);int human=U(item+4)==4,p1=human&&U(item)==marker;
        int idx=human?(p1?r.car:secondCar):botIndex(b++);
        if(idx<0||idx>=NC)return;DWORD model=carNode(idx);if(!model)return;
        U(item)=nodeData(model);
        if(human){h++;if(p1){playerNode=model;U(ctx+0xc28)=model;}}
    }
    if(h!=humans||b!=r.bots)return;
    if(humans==2){
        __asm {pushad}
        __asm {mov eax,ctx}
        __asm {mov edx,2}
        __asm {mov ecx,470100h}
        __asm {call ecx}
        __asm {popad}
    }
    U(ctx+0xb80)=U(ctx+0xb84)=humans==2?3:2;U(ctx+0xb88)=1;U(ctx+0x48)=r.laps;
    setupModes();
}
/* Only the two supported single-driver campaign grids. */
static int campaignElimination(void){
    return configured&&eventId>=0&&selectedRace.mode==2&&secondCar<0&&
        (selectedRace.bots==5||selectedRace.bots==7)&&
        selectedRace.laps*2==selectedRace.bots+1&&ourRace();
}
static void __cdecl adjustCut(DWORD crossing){
    if(!campaignElimination())return;
    int grid=U(0x785204),out=U(0x785210);
    DWORD *carsInOrder=(DWORD*)U(0x785224);
    if(grid!=selectedRace.bots+1||!carsInOrder||U(0x785208)!=(DWORD)selectedRace.laps)return;
    BYTE laps[8]={0};
    int current=-1,tail[2]={0};
    for(int i=0;i<grid;i++){
        DWORD car=carsInOrder[i],data=U(car+4),state=U(data+0x114);
        if(state!=1&&state!=4)continue;
        if(car==crossing)current=i;
        laps[i]=*(BYTE*)(data+0x12e);
    }
    int count=crossingCut(grid,out,laps,current,tail);
    /* Native code consumes these pointers immediately after the call.
       No other crossing on the same lap can satisfy the new out count. */
    U(0x785220)=U(0x785214)=U(0x78521c)=0;
    if(!count)return;
    int lap=laps[current];
    U(0x78521c)=carsInOrder[tail[0]];
    if(count==2)U(0x785214)=carsInOrder[tail[1]];
    U(0x785220)=crossing;
    *(BYTE*)0x785202=0;
    char line[128];
    sprintf_s(line,sizeof line,"FC%02d elimination grid=%d lap=%d out=%d remaining=%d",
        eventId+1,grid,lap,count,grid-out-count);
    logLine(line);
}
static const DWORD nativeOrder=0x4b0050;
__declspec(naked) static void eliminationOrderHook(void){
    __asm {call dword ptr [nativeOrder]}
    __asm {pushad}
    __asm {push esi}
    __asm {call adjustCut}
    __asm {add esp,4}
    __asm {popad}
    __asm {ret}
}
/* Two six-element columns at ctx+DCC and ctx+DE4, winner at ctx+DFC.
   Keep the final head-to-head in the live HUD and the separate winner
   field, never append a seventh row to the fixed split-time table. */
__declspec(naked) static void eliminationDetailHook(void){
    __asm {pushad}
    __asm {call campaignElimination}
    __asm {test eax,eax}
    __asm {jz regular}
    __asm {mov eax,52c5d0h}
    __asm {mov eax,[eax]}
    __asm {cmp dword ptr [eax+0dc8h],6}
    __asm {jb regular}
    __asm {popad}
    __asm {ret 4}
    __asm {regular: popad}
    __asm {push 46d1c0h}
    __asm {ret}
}
/* The native HUD already marks the last two cars, then just the last
   finalist. No colour override is required for either campaign grid. */

/* 483E4B is the Duel-only jump after the base patch's 483E3B call.
   At entry the stack holds format, actual wins, total. Leave the patch's
   numbers untouched for Collection, split screen and unrelated contexts. */
static void __cdecl campaignDuelResult(DWORD result,DWORD *total){
    if(!configured||!armed||eventId<0||selectedRace.mode!=7)return;
    DWORD ctx=U(0x52c5d0);
    if(!ctx||result!=ctx+0xd60||U(ctx)!=8||!ourRace())return;
    *total=duelResultTotal(eventId,selectedRace,secondCar,1,*total);
}
__declspec(naked) static void duelResultHook(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {lea eax,[esp+44]}
    __asm {push eax}
    __asm {push esi}
    __asm {call campaignDuelResult}
    __asm {add esp,8}
    __asm {popad}
    __asm {popfd}
    __asm {push 483684h}
    __asm {ret}
}
static void __cdecl setupName(char *out){if(armed)strcpy(out,script);}
static const DWORD nativeParser=0x48b490;
__declspec(naked) static void parseHook(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call setupName}
    __asm {add esp,4}
    __asm {popad}
    __asm {call dword ptr [nativeParser]}
    __asm {pushad}
    __asm {push eax}
    __asm {call parsed}
    __asm {add esp,4}
    __asm {popad}
    __asm {ret}

}
static void victory(int won){
    if(!armed||eventId<0||eventId>=NR)return;
    if(campaignElimination()){
        char info[112];
        sprintf_s(info,sizeof info,"FC%02d elimination result win=%d grid=%lu eliminated=%lu rows=%lu",
            eventId+1,won,U(0x785204),U(0x785210),U(U(0x52c5d0)+0xdc8));
        logLine(info);
    }
    if(!won||!verified||claimed||!ourRace()||secondCar>=0||slot!=raceSlot||!usable)return;
    DWORD replay=U(0x52febc);if(replay&&(U(replay+8)==1||U(replay+12)==3))return;
    if(extraMode(selectedRace)==2&&!expansion(71,(void*)1))return;
    /* The backing race can flag the sole driver as first even on timeout. */
    if(selectedRace.mode==DriftMode&&(!expansion(71,NULL)||expansion(315,NULL)<=0))return;
    int alreadyExpert=unlock.expert,oldRank=careerRank(&unlock);
    int oldBest=eventId>=0&&eventId<NR?progress.won[eventId]:0;
    Awards previousAwards=unlock.awards;
    int hadTrophy=unlock.challengeTrophy;
    snapshotReward(eventId);
    claimed=1;prize(&progress,eventId,selectedRace,raceLevel);refreshCareer();dirty=1;
    status(fcText(L"Vittoria! Auto, modalità e verso ottenuti nella Collezione."));
    int saved=saveNow();
    if(saved){
        if(eventId>=0&&eventId<NR&&playerNode&&upgradedCar39(reward,unlock.car[reward.car])){
            DWORD car=nodeData(playerNode);
            upgradePage39.kind=1;upgradePage39.items=1;
            carArt39(&upgradePage39,reward.car,(const char*)(car+0x3c),U(car+0x38),*(BYTE*)car);
        }
        findOpened(&opened,&unlock);
        detect40(&prizes40,&previousAwards,hadTrophy,&unlock);
        findAwards(&earnedNow,oldRank,oldBest,eventId,&progress,&unlock);
        if(!alreadyExpert&&unlock.expert)pendingExpert[slot]=1;
    }
    char line[140];sprintf_s(line,sizeof line,"FC%02d pilot=%d victory level=%d best=%d credits=%d saved=%d",
        eventId+1,slot+1,raceLevel,eventId>=0?progress.won[eventId]:0,unlock.credits,saved);
    logLine(line);
    if(eventId>=0){
        sprintf_s(line,sizeof line,"FC%02d car=%s %d->%d mode=%s %d->%d",eventId+1,
            cars[reward.car].id,reward.oldCar,unlock.car[reward.car],
            reward.mode>=8?extraRewardIcon(reward.mode):grammar[reward.mode],reward.oldMode,unlock.mode[reward.mode]);
        logLine(line);
    }
}
__declspec(naked) static void resultHook(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {movzx ecx,al}
    __asm {push ecx}
    __asm {call victory}
    __asm {add esp,4}
    __asm {popad}
    __asm {popfd}
    __asm {push 46cf60h}
    __asm {ret}
}


/* The native result screen and the record table consume the same candidate
   at different times. Remember the submitting race before it leaves the
   results screen. The next valid submission replaces this provenance. */
static int suppressCampaignRecord;
static DWORD campaignPointsBoard(void){
    DWORD ctx=U(0x52c5d0);
    if(!configured||!verified||!usable||slot!=raceSlot||!ctx)return 0;
    return pointsBoard(eventId,selectedRace,secondCar,ourRace(),U(ctx));
}
static int currentPointsSubmission(DWORD expected){
    return pointsSubmission(claimed,expected,U(0x79ba38),U(0x79ba3c),U(0x79ba44));
}
/* A result outside the top five skips native insertion. Select the points
   page independently, using the live course node (not the record index).
   FR2 still decides whether to ask for initials and play the score cue. */
static void selectPointsResults(DWORD board){
    DWORD track=U(U(0x52c5d0)+0xc34);
    DWORD group=cars[selectedRace.car].group;
    if(*(BYTE*)0x530059&&currentPointsSubmission(board))
        group=U(0x79ba3c);
    if(!track||group<1||group>5)return;
    U(0x79ba48)=track;
    U(0x79ba50)=group;
    U(0x79ba58)=board;
}
/* Page 38 has already shown the race result. For these exhibitions
   there is no entry to edit (page 15) or store (page 16). Resume at
   the same state-16 awards transition used when leaving page 16. */
static int prepareRecordScreen(void){
    DWORD board=campaignPointsBoard();
    if(board){selectPointsResults(board);return 0;}
    if(!campaignElimination())return 0;
    suppressCampaignRecord=0;
    *(BYTE*)0x530058=0;
    *(BYTE*)0x530059=0;
    logLine("Elimination results closed, continuing to awards without record entry");
    return 1;
}
__declspec(naked) static void recordScreenHook(void){
    __asm {pushad}
    __asm {call prepareRecordScreen}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz regular}
    __asm {add esp,4}
    __asm {push 46cad7h}
    __asm {ret}
    __asm {regular: push 4e10b0h}
    __asm {ret}
}
static void captureRecordSource(void){
    suppressCampaignRecord=eventId>=0&&ourRace();
    if(!suppressCampaignRecord)return;
    /* FR2 has already evaluated the objective and calculated points.
       Accept only the matching table and the native higher-is-better sort. */
    DWORD board=campaignPointsBoard();
    if(!currentPointsSubmission(board))return;
    suppressCampaignRecord=0;
    char line[128];
    sprintf_s(line,sizeof line,"FC%02d %s points=%lu board=%lu group=%lu",
        eventId+1,grammar[selectedRace.mode],U(U(0x52c5d0)+0xd6c),board,U(0x79ba3c));
    if(board==SmashBoard){
        size_t used=strlen(line);
        sprintf_s(line+used,sizeof line-used," clocks=%lu",U(0x785360));
    }
    logLine(line);
}
__declspec(naked) static void recordCandidateHook(void){
    __asm {pushad}
    __asm {call captureRecordSource}
    __asm {popad}
    __asm {push 46cdd0h}
    __asm {ret}
}
__declspec(naked) static void recordInsertHook(void){
    __asm {cmp suppressCampaignRecord,0}
    __asm {je native}
    __asm {mov suppressCampaignRecord,0}
    /* Same callee cleanup as the native table insertion. The caller then
       clears the pending flag and completes the post-race transition. */
    __asm {ret 12}
    __asm {native: push 4e0d90h}
    __asm {ret}
}
