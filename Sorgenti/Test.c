#include "Carriera.h"
#include "Avvisi.h"
#include <assert.h>
#undef assert
#define assert(expr) do{if(!(expr)){fprintf(stderr,"Test.c:%d: %s failed\n",__LINE__,#expr);exit(1);}}while(0)
#include "CatalogoMenu.h"
#define U(a) (*(DWORD*)(a))
static BYTE baseTrophies[3][4],baseShields[3][8],baseCups[3][9];
#include "Profilo.h"
static void profileTests(void){
    if(!GetFullPathNameW(L"test-piloti",MAX_PATH,storeDir,NULL)||!CreateDirectoryW(storeDir,NULL))abort();
    /* Win the Explorer on Hard, then the F-100 on Medium. Switch slots
       between saves to force a fresh read of the same career. */
    assert(selectSlot(0,0)&&!unlock.complete);
    Race explorer=races[18],other=races[2];
    assert(!strcmp(cars[explorer.car].id,"EXPLORER")&&explorer.car!=other.car);
    prize(&progress,18,explorer,3);dirty=1;assert(saveNow());
    assert(selectSlot(1,0)&&selectSlot(0,0)&&available(&unlock,explorer,-1)==3);
    prize(&progress,2,other,2);dirty=1;assert(saveNow());
    assert(selectSlot(1,0)&&!unlock.complete&&selectSlot(0,0));
    Race mixed=other;mixed.car=explorer.car;
    assert(available(&unlock,explorer,-1)==3&&available(&unlock,other,-1)==2);
    assert(available(&unlock,mixed,-1)==3&&available(&unlock,mixed,other.car)==2);
    assert(unlock.mode[other.mode]==2&&unlock.layout[other.track][other.rev]==2);
    mixed.rev=!mixed.rev;assert(!available(&unlock,mixed,-1));
    assert(selectSlot(0,1)&&!unlock.complete);
    prize(&progress,0,races[0],3);dirty=1;assert(saveNow());
    assert(selectSlot(1,0)&&!unlock.complete);
    prize(&progress,1,races[1],3);dirty=1;assert(saveNow());
    assert(selectSlot(0,0)&&!unlock.awards.tokens);
    assert(selectSlot(1,0)&&unlock.awards.tokens==1&&tokenWon(&progress,3,1));
    assert(selectSlot(1,1)&&!unlock.awards.tokens);
    prize(&progress,1,races[1],1);dirty=1;assert(saveNow());
    assert(selectSlot(0,0)&&unlock.complete==1&&progress.won[0]==3&&!progress.won[1]);
    assert(selectSlot(0,1)&&!unlock.complete);
    assert(selectSlot(1,0)&&progress.won[1]==1);
    assert(selectSlot(0,0)&&!progress.won[0]);
    /* FC07 used to grant Elimination and now grants Seconds Out. */
    wchar_t file[MAX_PATH];swprintf_s(file,MAX_PATH,L"%ls\\Pilota3.dat",storeDir);
    PreviousSave old={PreviousSaveFormat};old.won[6]=2;old.emblems[0][4]=3;
    FILE *fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&old,sizeof old,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.complete==0&&unlock.car[legacyEvents[6].car]==2&&unlock.layout[legacyEvents[6].track][0]==2&&unlock.mode[2]==2&&unlock.mode[5]==2&&progress.emblems[0][4]==3);
    prize(&progress,19,races[19],3);dirty=1;assert(saveNow());
    assert(selectSlot(0,0)&&!unlock.mode[2]&&selectSlot(2,0)&&unlock.mode[2]==2&&unlock.mode[5]==3);
    assert(selectSlot(2,1)&&!unlock.mode[2]&&!unlock.mode[5]);
    assert(selectSlot(1,0));
    Save077 v76={Format076};v76.won[3]=3;v76.previousModeRewards[2]=2;
    v76.emblems[0][4]=3;v76.noticesShown=255; /* formerly padding */
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v76,sizeof v76,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&progress.won[3]==3&&progress.previousModeRewards[2]==2);
    assert(progress.emblems[0][4]==3&&!progress.noticesShown);
    progress.noticesShown=ChallengeAward;dirty=1;assert(saveNow());
    assert(selectSlot(1,0)&&!progress.noticesShown);
    assert(selectSlot(2,0)&&progress.noticesShown==ChallengeAward);
    assert(selectSlot(2,1)&&!progress.noticesShown);
    assert(selectSlot(1,0));
    Save077 v77={Format077};
    /* Earn one of the removed Stock C rewards and every pre-0.7.8 GT event. */
    v77.won[66]=3;v77.won[21]=1;
    for(int e=0;e<76;e++)
        if(legacyEvents[e].theme==legacyEvents[65].theme&&e!=65)v77.won[e]=2;
    v77.noticesShown=CollectionAward;
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v77,sizeof v77,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.layout[legacyEvents[66].track][1]==3&&progress.won[21]==1);
    assert(unlock.car[races[21].car]==3&&unlock.car[legacyEvents[66].car]==3);
    assert(unlock.theme[legacyEvents[65].theme]&&!progress.won[30]);
    assert(!unlock.theme[legacyEvents[66].theme]&&progress.noticesShown==CollectionAward);
    dirty=1;assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
    assert(unlock.car[races[21].car]==3&&unlock.theme[legacyEvents[65].theme]);
    assert(selectSlot(2,1)&&!unlock.car[races[21].car]&&!unlock.theme[legacyEvents[65].theme]);
    assert(selectSlot(1,0));
    Save078 v78={Format078};memset(v78.won,3,sizeof v78.won);
    memset(v78.emblems,3,sizeof v78.emblems);v78.noticesShown=7;
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v78,sizeof v78,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.complete==NR&&unlock.legend&&unlock.expert);
    assert(nextNotice(&progress,&unlock)==0&&unlock.cupCredits==4095);
    assert(selectSlot(1,0));
    Save079 v79={0x46430205};
    v79.won[6]=2;v79.won[59]=3;v79.emblems[0][4]=3;
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v79,sizeof v79,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.car[events079[6].car]==2&&unlock.layout[events079[6].track][0]==2);
    assert(!progress.won[6]&&progress.won[71]==3&&!progress.won[72]&&progress.emblems[0][4]==3);
    assert(selectSlot(1,0));
    memset(v79.won,3,sizeof v79.won);memset(v79.emblems,3,sizeof v79.emblems);
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v79,sizeof v79,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.complete==NR&&unlock.legend&&unlock.expert);
    /* Updating a pilot must not lower a prior reward or double the credits.
       A later FC64 improvement should only increase Turbo. */
    assert(selectSlot(1,0));
    Save v85={Format085};v85.won[63]=2;v85.emblems[0][3]=3;
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v85,sizeof v85,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.complete==1&&unlock.credits==2&&unlock.mode[3]==2);
    assert(unlock.mode[1]==2&&progress.emblems[0][3]==3);
    prize(&progress,63,races[63],3);dirty=1;
    assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
    assert(unlock.mode[8]==3&&unlock.mode[1]==2&&unlock.mode[3]==2&&unlock.credits==3);
    assert(selectSlot(2,1));
    prize(&progress,63,races[63],3);dirty=1;
    assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
    assert(unlock.mode[8]==3&&!unlock.mode[1]&&!unlock.mode[3]&&unlock.complete==1);
    for(int turbo=0;turbo<=3;turbo++)for(int skills=0;skills<=3;skills++){
        assert(selectSlot(1,0));
        Save prev={Format0828};
        prev.won[GT70Event]=turbo;
        prev.won[VolcanoEvent]=skills;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&prev,sizeof prev,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[8]==turbo&&unlock.mode[1]==skills&&unlock.credits==turbo+skills);
        assert(unlock.car[races[GT70Event].car]==turbo&&unlock.layout[races[VolcanoEvent].track][1]==skills);
        prize(&progress,GT70Event,races[GT70Event],1);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[8]==turbo&&unlock.mode[1]==max(1,skills));
        prize(&progress,VolcanoEvent,races[VolcanoEvent],2);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[8]==max(2,turbo)&&unlock.mode[1]==max(1,skills));
        assert(unlock.complete==2&&unlock.credits==max(turbo,1)+max(skills,2));
    }
    puts("FC35/FC64: 16 prior grade pairs, replays, reload and independent mode rewards OK.");
    assert(selectSlot(1,0));
    for(int temple=0;temple<=3;temple++)for(int volcano=0;volcano<=3;volcano++){
        Save prev={Format0829};
        int flare=races[TempleEvent].car,classic=races[VolcanoEvent].car;
        prev.won[TempleEvent]=temple;
        prev.won[VolcanoEvent]=prev.previousModeRewards[8]=volcano;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&prev,sizeof prev,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.car[flare]==volcano&&unlock.car[classic]==temple);
        assert(unlock.mode[3]==temple&&unlock.mode[8]==volcano&&unlock.credits==temple+volcano);
        assert(unlock.layout[races[TempleEvent].track][1]==temple&&unlock.layout[races[VolcanoEvent].track][1]==volcano);
        prize(&progress,TempleEvent,races[TempleEvent],1);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.car[flare]==max(1,volcano)&&unlock.car[classic]==temple);
        prize(&progress,VolcanoEvent,races[VolcanoEvent],2);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.car[flare]==max(1,volcano)&&unlock.car[classic]==max(2,temple));
        assert(unlock.mode[3]==temple&&unlock.mode[4]==1&&unlock.mode[8]==max(2,volcano));
        assert(unlock.complete==2&&unlock.credits==max(temple,1)+max(volcano,2));
        assert(selectSlot(1,0));
    }
    puts("FC63/FC64: 16 prior grade pairs, replays, reload and independent car rewards OK.");
    for(int prior=0;prior<=3;prior++)for(int replay=0;replay<=3;replay++){
        Save v30={Format0830};
        Race temple=races[TempleEvent];
        v30.won[TempleEvent]=v30.previousCarRewards[temple.car]=prior;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&v30,sizeof v30,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[3]==prior&&!unlock.mode[4]&&unlock.car[temple.car]==prior);
        if(replay)prize(&progress,TempleEvent,temple,replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[3]==prior&&unlock.mode[4]==replay);
        assert(progress.won[TempleEvent]==max(prior,replay)&&unlock.credits==max(prior,replay));
        assert(unlock.car[temple.car]==max(prior,replay)&&unlock.layout[temple.track][1]==max(prior,replay));
        assert(selectSlot(1,0));
    }
    puts("FC63: 16 prior Racing Line and new Standard Race grades, save/reload OK.");
    const int changed33[]={45-1,53-1,71-1},old33[]={7,0,7},new33[]={10,7,2};
    for(int i=0;i<3;i++)for(int prior=0;prior<=3;prior++)for(int replay=0;replay<=3;replay++){
        int e=changed33[i],old=old33[i],now=new33[i];
        Save v32={Format0832};v32.won[e]=prior;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&v32,sizeof v32,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[old]==prior&&!unlock.mode[now]&&unlock.credits==prior);
        if(replay)prize(&progress,e,races[e],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[old]==prior&&unlock.mode[now]==replay);
        assert(progress.won[e]==max(prior,replay)&&unlock.credits==max(prior,replay));
        assert(unlock.car[races[e].car]==max(prior,replay)&&unlock.layout[races[e].track][races[e].rev]==max(prior,replay));
        assert(selectSlot(1,0));
    }
    puts("FC45/53/71: 48 previous grades, replays, independent mode rewards and reload OK");
    for(int a=0;a<=3;a++)for(int b=0;b<=3;b++)for(int replay=0;replay<=3;replay++){
        Save v33={Format0833};v33.won[40-1]=a;v33.won[50-1]=b;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&v33,sizeof v33,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[4]==a&&unlock.mode[0]==b&&unlock.credits==a+b);
        if(replay)prize(&progress,40-1,races[40-1],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[4]==a&&unlock.mode[0]==b&&unlock.mode[8]==replay);
        assert(progress.won[40-1]==max(a,replay)&&progress.won[50-1]==b);
        if(replay)prize(&progress,50-1,races[50-1],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[4]==max(a,replay)&&unlock.mode[0]==b&&unlock.mode[8]==replay);
        assert(unlock.credits==max(a,replay)+max(b,replay));
        assert(selectSlot(1,0));
    }
    puts("FC40/50: 64 grade combinations, both replays, independent awards and reload OK");
    for(int turbo=0;turbo<=3;turbo++)for(int chase=0;chase<=3;chase++)for(int replay=0;replay<=3;replay++){
        Save v34={Format0834};
        v34.won[4-1]=turbo;
        v34.won[40-1]=3; // Standard on Hard before 0.8.34, then Chase at its own grade.
        v34.previousModeRewards[4]=3;
        v34.previousModeRewards[0]=chase;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&v34,sizeof v34,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[8]==turbo&&unlock.mode[0]==chase&&unlock.mode[4]==3);
        assert(unlock.credits==turbo+3);
        if(replay)prize(&progress,4-1,races[4-1],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[8]==turbo&&unlock.mode[0]==max(chase,replay));
        if(replay)prize(&progress,40-1,races[40-1],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[8]==max(turbo,replay)&&unlock.mode[0]==max(chase,replay)&&unlock.mode[4]==3);
        assert(unlock.credits==max(turbo,replay)+3&&progress.won[40-1]==3);
        assert(selectSlot(1,0));
    }
    puts("FC04/40: 64 combinations of old Turbo, Chase and replay grades, including pre-0.8.34 Standard OK");
    // FC67 returned to Duel. Only 0.8.36 awarded Racing Line for it.
    const DWORD versions37[]={Format0833,Format0834,Format0835,Format0836};
    for(int v=0;v<4;v++)for(int i=0;i<3;i++)for(int prior=0;prior<=3;prior++)for(int replay=0;replay<=3;replay++){
        const int events[]={14-1,67-1,68-1};
        int e=events[i],old=v==3?mode0836(e):mode0835(e),now=races[e].mode;
        Save prev={0};prev.format=versions37[v];prev.won[e]=prior;
        if(v==3&&i!=2)prev.previousModeRewards[old]=prior;
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&prev,sizeof prev,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat);
        assert(unlock.mode[old]==prior&&unlock.mode[now]==(old==now?prior:0)&&unlock.credits==prior);
        if(replay)prize(&progress,e,races[e],replay);
        dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[old]==(old==now?max(prior,replay):prior));
        assert(unlock.mode[now]==(old==now?max(prior,replay):replay));
        if(i==1&&v<3)assert(!unlock.mode[3]);
        assert(progress.won[e]==max(prior,replay)&&unlock.credits==max(prior,replay));
        assert(unlock.car[races[e].car]==max(prior,replay)&&unlock.layout[races[e].track][races[e].rev]==max(prior,replay));
        assert(selectSlot(1,0));
    }
    Save mixed37={Format0836};
    mixed37.won[66]=3;mixed37.previousModeRewards[7]=1;mixed37.previousModeRewards[3]=3;
    assert(upgrade0837(&mixed37));
    Unlocks mixedUnlock;compute(&mixed37,&mixedUnlock);
    assert(mixedUnlock.mode[7]==1&&mixedUnlock.mode[3]==3);
    puts("FC14/67/68: 192 upgrade and replay cases, 0.8.33-36, mixed rewards OK");
    Save v19={Format0819};v19.won[5]=2;
    fixture=_wfopen(file,L"wb");assert(fixture);
    assert(fwrite(&v19,sizeof v19,1,fixture)==1&&fclose(fixture)==0);
    assert(selectSlot(2,0)&&unlock.complete==1&&unlock.mode[0]==2&&unlock.credits==2);
    assert(progress.won[5]==2&&unlock.car[races[5].car]==2&&unlock.layout[races[5].track][1]==2);
    prize(&progress,5,races[5],3);dirty=1;
    assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
    assert(unlock.mode[0]==2&&unlock.mode[2]==3&&unlock.credits==3);
    assert(selectSlot(2,1));
    prize(&progress,5,races[5],3);dirty=1;
    assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
    assert(!unlock.mode[0]&&unlock.mode[2]==3&&unlock.complete==1);
    puts("FC06: prior Chase reward preserved, fresh Elimination win isolated.");
    for(int source=0;source<4;source++){
        int version=source!=0;
        int chase=source<2?2:source==3?1:0,duel=source>=2?2:0;
        assert(selectSlot(1,0));
        Save prev={source==0?Format0824:source==1?Format0826:Format0827};
        if(source==3)prev.previousModeRewards[0]=1;
        prev.won[21]=2;
        if(version){prev.won[6]=1;prev.driftGrade=1;}
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&prev,sizeof prev,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&progress.format==SaveFormat&&unlock.complete==1+version);
        assert(unlock.mode[0]==chase&&unlock.mode[7]==duel&&unlock.credits==2+version&&unlock.mode[DriftMode]==version);
        assert(unlock.car[races[21].car]==2&&unlock.layout[races[21].track][0]==2);
        prize(&progress,21,races[21],3);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(unlock.mode[0]==chase&&unlock.mode[7]==duel&&unlock.mode[1]==3&&unlock.credits==3+version);
        assert(selectSlot(2,1));
        prize(&progress,21,races[21],3);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0));
        assert(!unlock.mode[0]&&!unlock.mode[7]&&unlock.mode[1]==3&&unlock.complete==1);
    }
    puts("FC22: retained Chase and Duel grades, Drift data, Skills replay and clean profile OK.");
    for(int e=0;e<NR;e++)if(races[e].mode==DriftMode){
        assert(races[e].laps==2&&races[e].bots==0&&engineMode(races[e])==5);
        assert(selectSlot(1,0));
        Save prev={Format0824};prev.won[e]=3;prev.driftGrade=prev.legacyCup=255; /* old padding */
        fixture=_wfopen(file,L"wb");assert(fixture);
        assert(fwrite(&prev,sizeof prev,1,fixture)==1&&fclose(fixture)==0);
        assert(selectSlot(2,0)&&unlock.complete==1&&unlock.mode[mode0824(e)]==3&&!canConfirm(&unlock,4,4));
        prize(&progress,e,races[e],1);dirty=1;
        assert(saveNow()&&selectSlot(1,0)&&selectSlot(2,0)&&canConfirm(&unlock,4,4));
        assert(unlock.mode[DriftMode]==1&&progress.won[e]==3&&unlock.mode[mode0824(e)]==3);
        assert(selectSlot(2,1)&&selectSlot(1,0)&&selectSlot(2,0));
        assert(!canConfirm(&unlock,4,4)&&!unlock.complete&&!progress.driftGrade);
        for(int native=0;native<=1;native++){
            RewardPage q[NoticeLimit]={0};
            q[0].kind=1;q[1].kind=9;q[2].items=1;q[2].kind=native?7:5;q[3].kind=5;
            DWORD used=3+native,shown=used;
            bindDriftNotice(q,&used,&shown,0);
            bindDriftNotice(q,&used,&shown,0);
            assert(used==4&&shown==used&&q[2].kind==7&&q[2].items==1&&!strcmp(q[2].picture[0],"DRIFT")&&q[3].kind==5);
            bindDriftNotice(q,&used,&shown,1);
            assert(used==3&&shown==3&&q[2].kind==5);
        }
    }
    puts("Drift: 6 prior rewards, first actual win, reload, profile overwrite, independent gate and single unlock page OK.");
    assert(selectSlot(0,1));
    prize(&progress,1,races[1],3);prize(&progress,2,races[2],3);dirty=1;
    assert(saveNow()&&selectSlot(2,0)&&selectSlot(0,0));
    assert(progress.won[1]==3&&progress.won[2]==3&&unlock.credits==6);
    assert(openRace(&unlock,18)&&openRace(&unlock,30)&&!openRace(&unlock,72));
    CloseHandle(lockFile);lockFile=INVALID_HANDLE_VALUE;
    puts("Career save, reload, per-slot isolation and confirmed reset: OK");
}
static void completeOriginal(int pilot){
    memset(baseTrophies[pilot]+1,1,3);
    memset(baseShields[pilot]+1,1,7);
    memset(baseCups[pilot]+1,1,8);
}
static void nativeProfileTests(void){
    slot=-1;usable=dirty=missingCareer=0;
    assert(GetFullPathNameW(L"test-native-pilots",MAX_PATH,storeDir,NULL)&&CreateDirectoryW(storeDir,NULL));
    assert(selectSlot(2,0)&&!unlock.complete);
    completeOriginal(1);completeOriginal(2);
    assert(!originalComplete(0)&&originalComplete(1)&&originalComplete(2));
    BYTE *rows[]={baseTrophies[1],baseShields[1],baseCups[1]};
    int sizes[]={4,8,9};
    for(int r=0;r<3;r++)for(int i=1;i<sizes[r];i++){
        rows[r][i]=0;
        assert(!originalComplete(1)&&originalComplete(2));
        rows[r][i]=1;
    }
    /* Awards may arrive after the first request, without a slot change. */
    assert(selectSlot(2,0)&&unlock.complete==NR&&unlock.legend&&unlock.expert);
    assert(validSave(&progress)&&!nextNotice(&progress,&unlock)&&unlock.cupCredits==4095);
    wchar_t file[MAX_PATH];pathFor(file,L"dat");
    assert(GetFileAttributesW(file)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND);
    Save full=progress;
    assert(!legacyCredits(&progress));
    dirty=1;assert(saveNow());
    resetPilot(0);
    assert(slot==0&&!unlock.complete&&!unlock.cupCredits);
    assert(selectSlot(1,0)&&unlock.legend&&!memcmp(&progress,&full,sizeof full));
    pathFor(file,L"dat");
    assert(GetFileAttributesW(file)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND);
    assert(selectSlot(2,0)&&!memcmp(&progress,&full,sizeof full));
    /* Explicit reset outranks even a complete set of native flags. */
    resetPilot(1);
    assert(selectSlot(1,0)&&!unlock.complete&&!unlock.cupCredits);
    assert(selectSlot(2,0)&&unlock.legend&&selectSlot(1,0)&&!unlock.complete);
    prize(&progress,0,races[0],1);dirty=1;assert(saveNow());
    assert(selectSlot(0,0)&&!unlock.complete&&selectSlot(1,0)&&unlock.complete==1&&unlock.credits==1);
    assert(selectSlot(2,0)&&unlock.legend);
    FILE *broken=_wfopen(file,L"wb");assert(broken&&fputc(42,broken)==42&&!fclose(broken));
    assert(!selectSlot(1,0)&&!usable&&!unlock.legend&&!missingCareer);
    assert(selectSlot(2,0)&&!memcmp(&progress,&full,sizeof full));
    broken=_wfopen(file,L"rb");assert(broken&&fgetc(broken)==42&&fgetc(broken)==EOF&&!fclose(broken));
    puts("Native awards: complete, incomplete, late load, reset, partial and unreadable career OK.");
    completeOriginal(0);
    for(int source=0;source<3;source++)for(int target=0;target<3;target++){
        Save expected[3];
        for(int p=0;p<3;p++){
            assert(selectSlot(p,1));
            prize(&progress,p,races[p],p+1);dirty=1;assert(saveNow());
            expected[p]=progress;
        }
        assert(selectSlot(source,0));
        pendingExpert[target]=1;
        resetPilot(target);
        assert(!pendingExpert[target]&&!unlock.expert);
        assert(slot==target&&usable&&!dirty&&!unlock.complete&&!unlock.cupCredits);
        for(int i=1;i<=3;i++)assert(!canConfirm(&unlock,4,i));
        expected[target]=progress;
        for(int i=1;i<=3;i++){
            int p=(target+i)%3;
            assert(selectSlot(p,0)&&!memcmp(&progress,&expected[p],sizeof progress));
        }
    }
    CloseHandle(lockFile);lockFile=INVALID_HANDLE_VALUE;
    puts("Reset isolation across three pilots: 9/9 combinations OK.");
}
static void menuTests(void){
    int events[NR]={0},models[NC]={0};
    for(int theme=1;theme<=THEMES;theme++){
        Entry all[NR],row[8];
        int n=listEntries(theme,all),seen=0,page=0;
        assert(n>0);
        if(theme==6){
            Entry stock[8];
            assert(n==4&&pageEntries(all,n,0,stock)==4);
            for(int i=0;i<4;i++)assert(stock[i].kind==EVENT&&cars[races[stock[i].id].car].group==5);
        }
        if(theme==5||theme==14)assert(n<=8);
        do{int count=pageEntries(all,n,page,row);
            for(int i=0;i<count;i++){
                if(row[i].kind==MORE){assert(i==count-1);page=row[i].id;continue;}
                assert(row[i].kind==EVENT);
                int event=row[i].id,car=races[event].car;
                assert(eventThemes[event]==originalThemes[theme]);
                events[event]++;models[car]++;seen++;
            }
        }while(seen<n);
    }
    int stockClasses=0;
    for(int i=0;i<NC;i++){
        assert(models[i]>0);
        if(cars[i].group==5){assert(models[i]==1);stockClasses++;}
    }
    assert(stockClasses==4);
    for(int i=0;i<NR;i++)assert(events[i]==1);
    puts("Native Challenge: all 73 events directly selectable across 16 groups and 59 cars.");

}
static void distributionTests(void){
    int counts[NM]={0},directions[NT][2]={0};
    const int expected[NM]={6,6,7,5,7,6,6,5,6,6,7,6};
    Race oil68=races[68-1],town33=races[33-1];
    assert(oil68.mode==0&&oil68.rev&&oil68.bots==4&&oil68.laps==9&&!strcmp(cars[oil68.car].id,"X13")&&!strcmp(tracks[oil68.track].id,"ALASC"));
    assert(town33.mode==2&&!town33.rev&&!strcmp(cars[town33.car].id,"FOCUS_WRC")&&!strcmp(tracks[town33.track].id,"ALASA"));
    Race f1=races[14-1],rally67=races[67-1];
    assert(f1.mode==0&&!f1.rev&&f1.bots==4&&f1.laps==9&&!strcmp(cars[f1.car].id,"X15")&&!strcmp(tracks[f1.track].id,"DESC"));
    assert(rally67.mode==7&&!rally67.rev&&rally67.bots==3&&rally67.laps==3&&!strcmp(cars[rally67.car].id,"FOCUS_WRC")&&!strcmp(tracks[rally67.track].id,"ALASB"));
    Race convertible=races[4-1];
    assert(convertible.mode==0&&!convertible.rev&&convertible.bots==4&&!strcmp(cars[convertible.car].id,"X09")&&!strcmp(tracks[convertible.track].id,"BAYA"));
    Race svt40=races[40-1],escort50=races[50-1];
    assert(svt40.mode==8&&svt40.rev&&svt40.bots==7&&svt40.laps==3&&!strcmp(cars[svt40.car].id,"LIGHTNING_SVT")&&!strcmp(tracks[svt40.track].id,"OVAL1F"));
    assert(escort50.mode==4&&!escort50.rev&&escort50.laps==3&&escort50.bots==7&&!strcmp(cars[escort50.car].id,"X18")&&!strcmp(tracks[escort50.track].id,"ENGA"));
    Race mach=races[53-1],ex=races[71-1],fx=races[45-1];
    assert(mach.mode==7&&mach.rev&&!strcmp(cars[mach.car].id,"MACH3")&&!strcmp(tracks[mach.track].id,"ENGB"));
    assert(ex.mode==2&&!ex.rev&&!strcmp(cars[ex.car].id,"EX")&&!strcmp(tracks[ex.track].id,"PACC"));
    assert(fx.mode==10&&!fx.rev&&fx.laps==4&&fx.bots==3&&!strcmp(cars[fx.car].id,"F150_2004")&&!strcmp(tracks[fx.track].id,"PACB"));
    Race stockC=races[22-1];
    assert(stockC.mode==1&&stockC.rev==0&&stockC.laps==1&&!stockC.bots);
    assert(!strcmp(cars[stockC.car].id,"TAURUS_STOCK_C")&&!strcmp(tracks[stockC.track].id,"OVAL1F"));
    Race escort=races[6-1];
    assert(escort.mode==2&&escort.rev==1&&escort.laps==4&&escort.bots==7);
    assert(!strcmp(cars[escort.car].id,"X14")&&!strcmp(tracks[escort.track].id,"ALASB"));
    Race f150=races[TempleEvent],f100=races[VolcanoEvent];
    assert(f150.mode==4&&f150.rev==1&&f150.laps==3&&f150.bots==7);
    assert(f100.mode==8&&f100.rev==1&&f100.laps==3&&f100.bots==7);
    assert(!strcmp(cars[f100.car].id,"F100_1965")&&!strcmp(tracks[f100.track].id,"JUNGB"));
    Race gt70=races[35-1];
    assert(gt70.mode==1&&gt70.rev==1&&gt70.laps==1&&!gt70.bots);
    assert(!strcmp(cars[gt70.car].id,"X20")&&!strcmp(tracks[gt70.track].id,"ENGA"));
    assert(!strcmp(cars[f150.car].id,"F150")&&!strcmp(tracks[f150.track].id,"JUNGA"));
    for(int i=0;i<NR;i++){
        Race r=races[i];counts[r.mode]++;directions[r.track][r.rev]++;
        if(r.mode==1||r.mode==3||r.mode==5||r.mode==6){
            assert(!r.bots);
            if(i==22-1){
                assert(tracks[r.track].course==19&&cars[r.car].group==5);
                assert(pointsBoard(i,r,-1,1,engineMode(r))==SkillsBoard);
                assert(pointsSubmission(1,SkillsBoard,SkillsBoard,5,DescendingPoints));
            }else if(i==GT70Event){
                assert(tracks[r.track].course==7&&cars[r.car].group==4&&r.rev);
                assert(pointsBoard(i,r,-1,1,engineMode(r))==SkillsBoard);
                assert(pointsSubmission(1,SkillsBoard,SkillsBoard,4,DescendingPoints));
            }else assert(tracks[r.track].course==0);
            assert(r.laps==(r.mode==6?2:1));
        }
        if(r.mode==9)assert(r.laps==2&&r.bots==7);
    }
    int models[NC]={0},earlyRoad[NT][2]={0},asphalt=0,dirt=0;
    Race last=races[NR-1];
    assert(last.rev&&!strcmp(tracks[last.track].id,"OVAL2")&&!strcmp(cars[last.car].id,"FORD_GT"));
    for(int e=0;e<NR;e++){
        Race r=races[e];
        assert(challengeSurfaceAllowed(r));
        if(e<NC)assert(models[r.car]==0);
        models[r.car]++;
        if(tracks[r.track].offroad)dirt++;
        else if(++asphalt<=35)assert(!earlyRoad[r.track][r.rev]++);
        for(int j=0;j<e;j++){
            Race prior=races[j];
            if(prior.track==r.track&&prior.rev==r.rev)assert(prior.car!=r.car&&prior.mode!=r.mode);
        }
    }
    assert(dirt==24&&asphalt==49);
    for(int c=0;c<NC;c++){
        if(cars[c].group==3)assert(models[c]==2||models[c]==3);
        else assert(models[c]==(c==last.car?2:1));
        for(int t=0;t<NT;t++){
            Race candidate=last;candidate.car=c;candidate.track=t;
            assert(challengeSurfaceAllowed(candidate)==((cars[c].group==3)==tracks[t].offroad));
        }
    }
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++){
        assert(directions[t][d]>=1&&directions[t][d]<=(tracks[t].offroad?1:2));
    }
    Save save={SaveFormat};Unlocks u;
    for(int e=0;e<NR-2;e++)prize(&save,e,races[e],3);
    compute(&save,&u);assert(!openRace(&u,NR-1)&&!u.layout[last.track][last.rev]);
    prize(&save,NR-2,races[NR-2],1);compute(&save,&u);
    assert(openRace(&u,NR-1)&&!u.layout[last.track][last.rev]);
    prize(&save,NR-1,last,1);compute(&save,&u);
    assert(u.complete==NR&&u.allRewards);
    for(int m=0;m<NM;m++)assert(counts[m]==expected[m]);
}
static void separationTests(void){
    Save s={SaveFormat},before=s;Unlocks u;
    for(int e=0;e<NR;e++)prize(&s,-1,races[e],3);
    assert(!memcmp(&s,&before,sizeof s));
    for(int e=0;e<NR;e++){
        Save race=before;prize(&race,e,races[e],3);compute(&race,&u);
        assert(!memcmp(race.emblems,before.emblems,sizeof race.emblems));
        for(int i=1;i<=4;i++)assert(canConfirm(&u,4,i)==(races[e].mode==7+i));
    }
    for(int bits=0;bits<32;bits++){
        compute(&before,&u);u.mode[4]=bits&1;
        for(int i=1;i<=4;i++)u.mode[7+i]=!!(bits&(1<<i));
        for(int i=0;i<5;i++){
            assert(canConfirm(&u,4,i)==!!(bits&(1<<i)));
            assert(!canConfirm(NULL,4,i));
        }
    }
    wchar_t file[MAX_PATH];
    assert(GetFullPathNameW(L"test-credit",MAX_PATH,storeDir,NULL)&&CreateDirectoryW(storeDir,NULL));
    assert(CreateDirectoryW(L"FR2Collection311",NULL));
    wcscpy_s(file,MAX_PATH,L"FR2Collection311\\Pilot2.dat");
    CollectionSnapshot snapshot={0x31314346},after;
    memset(snapshot.earned,3,sizeof snapshot.earned);
    for(int missing=-1;missing<3;missing++){
        if(missing>=0)snapshot.earned[missing][29]=2;
        FILE *f=_wfopen(file,L"wb");assert(f&&fwrite(&snapshot,sizeof snapshot,1,f)==1&&!fclose(f));
        assert(!readCupCredits(0)&&!readCupCredits(2));
        unsigned mask=readCupCredits(1);
        assert(mask==(0x700u ^ (missing<0?0:1u<<(8+missing))));
        compute(&s,&u);creditCups(&u,mask|255);assert(!u.collectionTrophy);creditCups(&u,1u<<DriftMode);assert(u.collectionTrophy==(missing<0));
        f=_wfopen(file,L"rb");assert(f&&fread(&after,sizeof after,1,f)==1&&!fclose(f));
        assert(!memcmp(&snapshot,&after,sizeof after)&&!memcmp(&s,&before,sizeof s));
        if(missing>=0)snapshot.earned[missing][29]=3;
    }
    assert(DeleteFileW(file));
    DriftSnapshot drift={0x35315244};memset(drift.earned,3,sizeof drift.earned);
    wcscpy_s(file,MAX_PATH,L"FR2Collection311\\Drift2.dat");
    for(int bits=0;bits<4;bits++){
        drift.earned[29]=bits;
        FILE *f=_wfopen(file,L"wb");assert(f&&fwrite(&drift,sizeof drift,1,f)==1&&!fclose(f));
        assert(readCupCredits(1)==(bits==3?1u<<DriftMode:0));
        assert(!readCupCredits(0)&&!readCupCredits(2));
    }
    assert(DeleteFileW(file));
    wcscpy_s(file,MAX_PATH,L"FR2Collection311\\Directions2.dat");
    BYTE badges[160]={0};
    baseCups[1][5]=baseCups[1][7]=1;
    assert(!readCupCredits(1));
    for(int m=Racing40;m<=TimeAttack40;m+=2){
        for(int t=0;t<16;t++){
            assert(!nativeSet40(badges,16,m));
            badges[t*10+m+2]=1;
        }
        assert(nativeSet40(badges,16,m)&&!nativeSet40(NULL,16,m)&&!nativeSet40(badges,15,m));
    }
    Directions40 d={0x34314344},readBack;
    for(int m=Racing40;m<=TimeAttack40;m+=2){
        for(int t=0;t<NT;t++)for(int bits=0;bits<=3;bits++){
            d.masks[m][t]=(BYTE)bits;
            FILE *f=_wfopen(file,L"wb");assert(f&&fwrite(&d,sizeof d,1,f)==1&&!fclose(f));
            unsigned expected=m==TimeAttack40?1u<<Racing40:0;
            if(t==NT-1&&bits==3)expected|=1u<<m;
            assert(readCupCredits(1)==expected&&!readCupCredits(0)&&!readCupCredits(2));
        }
    }
    baseCups[1][5]=baseCups[1][7]=0;
    assert(readCupCredits(1)==Checked40);
    FILE *fd=_wfopen(file,L"rb");
    assert(fd&&fread(&readBack,sizeof d,1,fd)==1&&!fclose(fd)&&!memcmp(&d,&readBack,sizeof d));
    for(int bad=0;bad<3;bad++){
        d.magic=bad==0?0:0x34314344;
        d.masks[4][29]=bad==1?4:3;
        fd=_wfopen(file,L"wb");assert(fd&&fwrite(&d,sizeof d-(bad==2),1,fd)==1&&!fclose(fd));
        assert(!readCupCredits(1));
    }
    assert(DeleteFileW(file));
    puts("Racing/Time Attack: stale flags, original badges, 30 tracks in both directions, pilot isolation, bad data OK.");
    puts("Career-only rewards, 32 independent mode combinations, read-only cup credits and isolation OK");
}
static void eliminationTests(void){
    const int sequences[2][4]={{2,2,1,0},{2,2,2,1}};
    int tested=0;
    for(int event=0;event<NR;event++)if(races[event].mode==2){
        for(int level=1;level<=4;level++){
            Race r=challengeRace(event,level);
            int grid=1+r.bots;
            assert(r.laps==(level<=2?3:4)&&grid==(level<=2?6:8));
            const int *sequence=sequences[grid==8];
            for(int start=0;start<grid;start++)for(int dir=-1;dir<=1;dir+=2){
                int tail[2],out=0;
                BYTE laps[8]={0};
                assert(!crossingCut(grid,0,laps,0,tail));
                memset(laps,1,grid);
                for(int lap=1;lap<=r.laps;lap++){
                    int quota=sequence[lap-1],need=grid-out-quota,seen=0,cuts=0;
                    for(int i=0;i<grid;i++){
                        int at=(start+dir*(i+lap)+grid*3)%grid;
                        if(!laps[at])continue;
                        int n=crossingCut(grid,out,laps,at,tail);
                        seen++;
                        assert(n==(seen==need?quota:0));
                        if(n){
                            cuts++;
                            for(int j=0;j<n;j++){
                                assert(tail[j]!=at&&laps[tail[j]]==lap);
                                laps[tail[j]]=0;
                            }
                            out+=n;
                            assert(!crossingCut(grid,out,laps,at,tail));
                            assert(!crossingCut(grid,out,laps,tail[0],tail));
                        }
                        laps[at]++;
                    }
                    assert(cuts==1&&seen==need);
                    if(lap==r.laps-1)assert(grid-out==2);
                }
                assert(out==grid-1);
                tested++;
            }
        }
    }
    int tail[2];
    BYTE lapped[8]={2,2,1,2,0,0};
    assert(crossingCut(6,2,lapped,2,tail)==0);
    assert(!crossingCut(6,2,lapped,1,tail));
    lapped[0]=3;
    assert(crossingCut(6,2,lapped,1,tail)==2&&tail[0]==2&&tail[1]==3);
    assert(!crossingCut(6,2,lapped,-1,tail)&&!crossingCut(7,2,lapped,1,tail));
    assert(!cutSize(6,4,5)&&!cutSize(6,2,1)&&!cutSize(6,3,2));
    assert(!cutSize(8,5,7)&&!cutSize(8,0,0)&&!cutSize(8,2,0));
    assert(tested==392);
    printf("Elimination: %d runs (6/3 and 8/4), close finishes, changing order and duplicate cuts OK\n",tested);
}
static void pointsTests(void){
    int counts[6]={0};
    for(int e=0;e<NR;e++)for(int level=1;level<=3;level++){
        Race r=challengeRace(e,level);
        DWORD expected=r.mode==0?2:r.mode==1?3:r.mode==5?5:0;
        int engine=engineMode(r);
        for(int type=1;type<=8;type++)
            assert(pointsBoard(e,r,-1,1,type)==(type==engine?expected:0));
        assert(!pointsBoard(e,r,0,1,engine));
        assert(!pointsBoard(e,r,-1,0,engine));
        assert(!pointsBoard(-1,r,-1,1,engine));
        assert(!pointsBoard(NR,r,-1,1,engine));
        Race other=r;other.mode=r.mode==0?1:0;
        assert(!pointsBoard(e,other,-1,1,engineMode(other)));
        counts[expected]++;
        int group=cars[r.car].group;
        for(DWORD board=0;board<=5;board++){
            assert(pointsSubmission(1,expected,board,group,0x4ae220)==(expected&&board==expected));
            assert(!pointsSubmission(0,expected,board,group,0x4ae220));
            assert(!pointsSubmission(1,expected,board,group,0x4ae1c0));
            assert(!pointsSubmission(1,expected,board,0,0x4ae220));
            assert(!pointsSubmission(1,expected,board,6,0x4ae220));
        }
    }
    assert(counts[2]==18&&counts[3]==18&&counts[5]==18&&counts[0]==165);
    puts("Scores: 6 Catch, 6 Driving Skills, 6 Smash x 3 grades, 55 other events isolated: OK");
}
static void duelTests(void){
    int count=0;
    for(int e=0;e<NR;e++){
        for(int level=1;level<=3;level++){
            Race r=challengeRace(e,level);
            if(r.mode!=7){assert(duelResultTotal(e,r,-1,1,3)==3);continue;}
            assert(r.laps==3&&r.bots==3);
            assert(duelResultTotal(e,r,-1,1,4)==3);
            for(int original=2;original<=9;original++){
                assert(duelResultTotal(-1,r,-1,1,original)==original);
                assert(duelResultTotal(e,r,-1,0,original)==original);
                assert(duelResultTotal(e,r,0,1,original)==original);
            }
            count++;
        }
    }
    assert(count==15);
    puts("Duel: 5 events x 3 grades, 3/3 total and unchanged Collection totals 2-9 OK.");
}
static void gridTests(void){
    for(int event=0;event<NR;event++){
        Race original=races[event];
        for(int level=1;level<=4;level++){
            Race actual=challengeRace(event,level),expected=original;
            if(actual.mode==0)assert(actual.bots==4&&actual.laps==9);
            if(actual.mode==7)assert(actual.bots==3&&actual.laps==3);
            if(original.mode==2||original.mode==4){
                expected.laps=original.mode==2&&level>=3?4:3;
                expected.bots=level>=3?7:5;
            }else if(original.mode==8){
                expected.laps=3;
                expected.bots=7;
            }
            assert(memcmp(&actual,&expected,sizeof actual)==0);
        }
    }
    puts("Career race grids and lap counts verified at all four difficulty levels.");
}
static void summaryTests(void){
    Save save={SaveFormat};Unlocks u;
    compute(&save,&u);
    CollectionCounts c=collectionCounts(&u);
    assert(SummaryLayouts==60&&!c.cars&&!c.layouts&&!c.modes&&collectionPercent(c,0,TrophyTotal)==0);
    /* Route 50 opens in reverse first. Improving it must not grant a new direction. */
    Race first=races[0];assert(first.rev);
    prize(&save,0,first,1);compute(&save,&u);
    c=collectionCounts(&u);
    assert(c.cars==1&&c.layouts==1&&c.modes==1&&collectionPercent(c,0,TrophyTotal)==300.0f/202);
    prize(&save,0,first,3);compute(&save,&u);
    assert(collectionCounts(&u).layouts==1);
    save.previousLayoutRewards[first.track][1]=2;
    save.previousLayoutRewards[first.track][0]=1;
    compute(&save,&u);c=collectionCounts(&u);
    assert(c.cars==1&&c.layouts==2&&c.modes==1&&collectionPercent(c,0,TrophyTotal)==400.0f/202);
    for(int start=0;start<2;start++){
        Unlocks partial={0};
        for(int i=0;i<SummaryLayouts;i++){
            int t=i%NT,dir=start^(i/NT);
            for(int grade=1;grade<=3;grade++){
                partial.layout[t][dir]=grade;
                assert(collectionCounts(&partial).layouts==i+1);
            }
        }
    }
    Save all={SaveFormat};BYTE seen[NT][2]={0};int distinct=0;
    for(int e=0;e<NR;e++){
        Race r=races[e];
        if(!seen[r.track][r.rev]){distinct++;seen[r.track][r.rev]=1;}
        prize(&all,e,r,3);compute(&all,&u);
        assert(collectionCounts(&u).layouts==distinct);
    }
    c=collectionCounts(&u);
    assert(c.cars==NC&&c.layouts==60&&c.modes==NM&&collectionPercent(c,TrophyTotal,TrophyTotal)==100);
    c.layouts--;assert(collectionPercent(c,TrophyTotal,TrophyTotal)==20100.0f/202);
    puts("Summary: 60 directions, both orders, 3 grades, 73 events, legacy overlap, 0 to 100 percent OK.");
}
static void menuAwardTests(void){
    const wchar_t *titles[]={L"Storiche",L"Americane",L"Pick-up",L"Coupé",L"Sfida globale",
        L"Focus vs GT",L"Rally e pick-up",L"Le dimensioni contano",L"Il mondo GT"};
    const wchar_t *expected[]={L"STORICHE",L"AMERICANE",L"PICK-UP",L"COUPÉ",L"SFIDA GLOBALE",
        L"FOCUS VS GT",L"RALLY E PICK-UP",L"LE DIMENSIONI CONTANO",L"IL MONDO GT"};
    for(int i=0;i<EXTRA_THEMES;i++){
        Entry cells[NR];
        wchar_t caption[100];
        int n=listEntries(8+i,cells);
        assert(n>0&&!wcscmp(themes[originalThemes[8+i]],titles[i]));
        themeCaption(8+i,n,0,caption,ARRAYSIZE(caption));
        assert(!wcsncmp(caption,expected[i],wcslen(expected[i])));
    }
    wchar_t paged[100];
    themeCaption(11,10,1,paged,ARRAYSIZE(paged));
    assert(!wcscmp(paged,L"COUPÉ   2/2"));
    /* Walk both directions across the actual 3.1.3 group sequence. */
    const int groups[]={1,2,2,3,4};
    int page=0,index=0;
    for(int dir=3;dir>=2;dir--)for(int n=1;n<=12;n++){
        int group=groups[index];
        if(!stepCareerPage(&page,group,dir))index=(index+(dir==3?1:4))%5;
        page=resumeCareerPage(page,group,dir,groups[index]);
        int ordinal=(dir==3?n:12-n)%12;
        assert(index==(ordinal<8?0:ordinal-7)&&page==(ordinal<8?ordinal:0));
        assert(!!pageCount(page)==!!page);
    }
    puts("9 uppercase themes and 12 trophy pages in both directions OK");
}
static void seriesMenuTests(void){
    wchar_t title[96],desc[224];
    int longest=0;
    for(int i=0;i<SeriesCount;i++){
        for(int mask=0;mask<16;mask++){
            Save save={SaveFormat};
            int first=NR,wins=0;
            for(int k=0;k<TokensPerSeries;k++){
                int e=series[i].event[k]-1;
                if(mask&(1<<k))save.won[e]=(BYTE)(1+k%3);
                else first=min(first,e);
            }
            Awards a;
            computeAwards(&save,&a);
            int next=missingSeriesEvent(&save,i,&wins);
            assert(next==(first==NR?-1:first)&&wins==a.seriesWins[i]);
            seriesCaption(&save,i,SeriesShields,title,96,desc,224);
            assert(!wcsstr(desc,L"FC")&&wcsstr(title,series[i].title)&&wcsstr(title,L"/4"));
            longest=max(longest,(int)wcslen(desc));
            if(next<0)assert(wcsstr(desc,L"Scudetto conquistato")&&a.shields==1);
            else{
                Race r=races[next];
                assert(!save.won[next]&&wcsstr(desc,cars[r.car].name)&&wcsstr(desc,tracks[r.track].name));
                assert(wcsstr(desc,dirs[r.rev])&&wcsstr(desc,L"qualsiasi difficoltà"));
            }
        }
        for(int k=0;k<TokensPerSeries;k++){
            Race r=races[series[i].event[k]-1];
            seriesCaption(NULL,i,FirstTokens+k,title,96,desc,224);
            assert(!wcsstr(desc,L"FC")&&wcsstr(desc,L"Difficile")&&wcsstr(desc,cars[r.car].name));
            assert(wcsstr(desc,modes[r.mode])&&wcsstr(desc,tracks[r.track].name)&&wcsstr(desc,dirs[r.rev]));
            longest=max(longest,(int)wcslen(desc));
        }
    }
    seriesCaption(NULL,1,FirstTokens,title,96,desc,224);
    assert(!wcscmp(desc,L"Vinci a Difficile con '55 THUNDERBIRD. Duello - Lost Village (Normale)."));
    Save start={SaveFormat};Unlocks u;
    compute(&start,&u);
    assert(eventThemes[0]==AmericanTheme&&openRace(&u,0));
    assert(idleDiscBrightness(eventThemes[0],1)==idleDiscBrightness(7,0));
    for(int i=0;i<THEMES;i++){
        assert(idleDiscBrightness(i,0)==154);
        if(i!=AmericanTheme)assert(idleDiscBrightness(i,1)==255);
    }
    printf("7 shields x 16 progress states, 28 token hints (max %d characters), USA disc and initial entry: OK\n",longest);
}
static void importedTests(void){
    Save s={SaveFormat};Unlocks u;
    int seen[NR]={0},saved=0;
    /* Token families follow FR3 CARDATA, even when the FR2 event theme differs. */
    const char *models[SeriesCount][TokensPerSeries]={
        {"MACH1_AGENT","MACH1_SIXTY","FR500","X22"},
        {"THUNDERBIRD","X05","THUNDERBIRD_2002","THUNDERBIRD_MOVIE"},
        {"COBRA","FOCUS_SVT","LIGHTNING_SVT","X10"},
        {"X01","49_COUPE","GRAN_TORINO","X23"},
        {"POWERSTROKE","X16","INDIGO","MACH3"},
        {"X12","X03","MUSTANG_68B","X11"},
        {"EXPLORER","F150_2004","X15","F100_1956"}
    };
    assert(ImportedCount==49&&TrophyTotal==71);
    for(int i=0;i<SeriesCount;i++){
        for(int k=0;k<TokensPerSeries;k++){
            int e=series[i].event[k]-1;
            assert(e>=0&&e<NR&&!seen[e]);seen[e]++;
            assert(!strcmp(cars[races[e].car].id,models[i][k]));
            prize(&s,e,races[e],1);compute(&s,&u);
            assert(!tokenWon(&s,i,k)&&u.awards.seriesWins[i]==k+1);
            assert(u.awards.shields==i+(k==3));
        }
    }
    for(int i=0;i<NR;i++)prize(&s,i,races[i],1);
    compute(&s,&u);
    assert(u.awards.shields==7&&!u.awards.tokens&&!u.awards.cups);
    for(int i=0;i<NR;i++)prize(&s,i,races[i],2);
    compute(&s,&u);
    assert(u.awards.cups==14&&!u.awards.tokens);
    assert(u.awards.cupSize[1]==24&&u.awards.cupSize[11]==4&&u.awards.cupSize[8]==2);
    for(int c=0;c<CompetitionCount;c++){
        assert(cupComplete(&u.awards,c));
        for(int i=0;i<NR;i++)if(inCompetition(i,c)){
            s.won[i]=1;compute(&s,&u);assert(!cupComplete(&u.awards,c));s.won[i]=2;
        }
        compute(&s,&u);
    }
    for(int i=0;i<SeriesCount;i++)for(int k=0;k<4;k++){
        int e=series[i].event[k]-1;
        prize(&s,e,races[e],3);prize(&s,e,races[e],1);compute(&s,&u);
        saved++;assert(tokenWon(&s,i,k)&&u.awards.tokens==saved);
    }
    assert(earnedImports(&u.awards)==49&&!u.legend);
    memset(s.won,3,sizeof s.won);memset(s.emblems,3,sizeof s.emblems);s.driftGrade=3;s.legacyCup=1;
    s.won[2]=2;compute(&s,&u);
    assert(u.allRewards&&u.awards.tokens==27&&!u.legend&&!u.expert);
    s.won[2]=3;compute(&s,&u);
    assert(u.legend&&u.expert&&trophyCount(&s,&u)==71);
    char paths[49][40];int count=0;
    for(int page=SeriesShields;page<EndCareerPages;page++){
        int n=pageCount(page);
        assert(n==7);
        for(int i=0;i<n;i++){
            assert(count<49);awardPath(page,i,paths[count],40);
            for(int j=0;j<count;j++)assert(_stricmp(paths[j],paths[count]));
            count++;
        }
    }
    assert(count==49);
    puts("28 tokens, 7 shields, 14 competition cups and 71 total awards OK");
}
static void independentCarTests(void){
    int events[NC],pairs=0;
    for(int i=0;i<NC;i++){
        int e=0;while(e<NR&&races[e].car!=i)e++;
        assert(e<NR);events[i]=e;
    }
    for(int i=0;i<NC;i++)for(int j=0;j<NC;j++)if(i!=j){
        Save s={SaveFormat};Unlocks u;
        int a=events[i],b=events[j];
        prize(&s,a,races[a],3);prize(&s,b,races[b],2);compute(&s,&u);
        Race mixed=races[b];mixed.car=i;
        assert(available(&u,races[a],-1)==3&&available(&u,mixed,-1)==3);
        assert(available(&u,races[b],-1)==2&&!u.expert);
        prize(&s,a,races[a],1);compute(&s,&u);
        assert(available(&u,mixed,-1)==3&&u.car[j]==2);
        pairs++;
    }
    for(int grade=1;grade<=3;grade++)for(int c=0;c<NC;c++){
        Unlocks u={0};u.car[c]=grade;
        for(int m=0;m<NM;m++)for(int d=0;d<2;d++){
            Race r=freeRace(c,0,m,d,0);
            u.mode[m]=0;u.layout[0][d]=1;assert(!available(&u,r,-1));
            u.mode[m]=1;u.layout[0][d]=0;assert(!available(&u,r,-1));
            u.layout[0][d]=1;assert(available(&u,r,-1)==grade);
            u.mode[m]=u.layout[0][d]=3;assert(available(&u,r,-1)==grade);
            assert(!available(&u,r,(c+1)%NC));
        }
    }
    printf("Independent grades OK: %d vehicles, %d ordered Hard/Medium pairs, %d modes, both directions.\n",NC,pairs,NM);
}
static void difficultyTests(void){
    independentCarTests();
    Save s={SaveFormat};Unlocks u;
    for(int e=0;e<NR;e++){
        Save single={SaveFormat};
        prize(&single,e,races[e],3);compute(&single,&u);
        assert(!u.expert&&available(&u,races[e],-1)==3);
        creditCups(&u,(1u<<NM)-1);
        assert(!u.expert&&!u.legend&&available(&u,races[e],-1)==3);
        prize(&s,e,races[e],3);compute(&s,&u);
        assert(u.expert==(e==NR-1));
    }
    assert(u.challengeTrophy&&!u.collectionTrophy&&u.expert&&!u.legend);
    for(int e=0;e<NR;e++)for(int grade=0;grade<3;grade++){
        Save partial=s;
        partial.won[e]=grade;
        partial.previousCredits=NR*3;
        memset(partial.previousCarRewards,3,sizeof partial.previousCarRewards);
        memset(partial.previousModeRewards,3,sizeof partial.previousModeRewards);
        memset(partial.previousLayoutRewards,3,sizeof partial.previousLayoutRewards);
        compute(&partial,&u);creditCups(&u,4095);
        assert(!u.expert&&available(&u,races[e],-1)==3&&available(&u,races[e],races[e].car)<=3);
        prize(&partial,e,races[e],3);compute(&partial,&u);
        assert(u.expert&&available(&u,races[e],-1)==4);
        prize(&partial,e,races[e],1);compute(&partial,&u);assert(u.expert);
    }
    compute(&s,&u);
    assert(nextNotice(&s,&u)==ChallengeAward);
    s.noticesShown|=ChallengeAward;
    assert(!nextNotice(&s,&u)&&available(&u,races[0],-1)==4);
    creditCups(&u,(1u<<NM)-1);assert(u.legend&&u.expert);
    memset(&s,0,sizeof s);compute(&s,&u);assert(!u.expert);
    puts("Super Hard: 73 individual wins blocked, 219 incomplete careers blocked, 73/73 Hard required, independent of Collection, reset OK");
}
static void finalAwardTests(void){
    for(int collectionFirst=0;collectionFirst<=1;collectionFirst++){
        Save s={SaveFormat};Unlocks u;
        compute(&s,&u);
        assert(!earnedAwards(&u)&&!trophyCount(&s,&u)&&careerRank(&u)==1);
        for(int pass=0;pass<2;pass++){
            if(pass==collectionFirst){
                for(int i=0;i<NR;i++)prize(&s,i,races[i],3);
            }else{
                s.legacyCup=1;for(int t=0;t<NT;t++)for(int m=0;m<LegacyModes;m++)s.emblems[t][m]=3;
            }
            compute(&s,&u);
            int next=nextNotice(&s,&u);
            assert(next==(pass==collectionFirst?ChallengeAward:CollectionAward));
            s.noticesShown|=(BYTE)next;
            if(!pass)assert(!u.legend&&u.expert==u.challengeTrophy&&!nextNotice(&s,&u));
        }
        assert(u.legend&&u.expert&&careerRank(&u)==6);
        assert(trophyCount(&s,&u)==TrophyTotal&&nextNotice(&s,&u)==FinalAward);
        s.noticesShown|=FinalAward;
        assert(!nextNotice(&s,&u));
        s.emblems[NT-1][LegacyModes-1]=1;compute(&s,&u);
        assert(u.challengeTrophy&&!u.collectionTrophy&&!u.legend&&u.expert);
        s.emblems[NT-1][LegacyModes-1]=3;
        for(int i=0;i<NR;i++)if(races[i].car==races[0].car)s.won[i]=2;
        compute(&s,&u);
        assert(u.complete==NR&&u.collectionTrophy&&!u.challengeTrophy&&!u.legend);
    }
    puts("Career trophies, last emblem, Hard unlocks, both completion orders and final medal: OK");
}
static void themeProgressTests(void){
    for(int difficulty=1;difficulty<=3;difficulty++){
        Save s={SaveFormat};Unlocks u;
        prize(&s,1,races[1],difficulty);prize(&s,2,races[2],difficulty);
        compute(&s,&u);
        assert(u.credits==2*difficulty&&u.complete==2);
        assert(u.car[races[1].car]==difficulty&&u.car[races[2].car]==difficulty);
        assert(openRace(&u,30)&&openRace(&u,18));
        assert(!openRace(&u,31)&&!openRace(&u,28)&&!openRace(&u,72));
        for(int i=0;i<3+2*difficulty;i++)assert(openRace(&u,i));
        prize(&s,1,races[1],1);compute(&s,&u);
        assert(u.credits==2*difficulty&&s.won[1]==difficulty);
    }
    for(int theme=1;theme<=THEMES;theme++){
        Entry row[NR];int count=listEntries(theme,row);
        for(int j=0;j<count;j++){
            Save s={SaveFormat};Unlocks u;
            int id=row[j].id;if(id==NR-1)continue;
            prize(&s,id,races[id],1);compute(&s,&u);
            assert(openRace(&u,id)&&!openRace(&u,NR-1));
            if(j+1<count&&row[j+1].id!=NR-1)assert(openRace(&u,row[j+1].id));
        }
    }
    puts("All 16 themes: next card, credit unlocks, Hard wins and final gate OK.");
}
static void upgradeTests39(void){
    const wchar_t *names[]={L"FACILE",L"MEDIO",L"DIFFICILE"};
    BYTE seen[NC]={0};
    int attempts=0,upgrades=0,shared=0;
    for(int e=0;e<NR;e++){
        Race r=races[e];
        seen[r.car]=1;
        for(int prior=0;prior<=3;prior++)for(int lvl=1;lvl<=4;lvl++){
            Save save={SaveFormat};Unlocks before,after;
            if(prior)prize(&save,e,r,prior);
            compute(&save,&before);
            RaceReward earned=eventReward(&before,e,lvl);
            prize(&save,e,r,lvl);compute(&save,&after);
            assert(earned.oldCar==prior&&after.car[r.car]==max(prior,min(lvl,3)));
            int upgraded=upgradedCar39(earned,after.car[r.car]);
            assert(upgraded==(prior>0&&prior<min(lvl,3)));
            assert(!upgradedCar39(earned,prior));
            attempts++;
            if(!upgraded)continue;
            upgrades++;
            wchar_t caption[64];gradeCaption(caption,earned.level,names);
            assert(!wcscmp(caption,earned.level==2?L"FACILE / MEDIO":L"FACILE / MEDIO / DIFFICILE"));
            RewardPage car={1},q[NoticeLimit]={0};car.items=1;
            carArt39(&car,r.car,"NATIVE",55,19);
            assert(car.label[0]==55&&car.value[0]==19&&!car.choice);
            if(r.car<35)assert(!strcmp(car.picture[0],"NATIVE"));
            else{char art[16];sprintf_s(art,sizeof art,"F16X%02d",r.car-35);assert(!strcmp(car.picture[0],art));}
            DWORD used=0,shown=0,cursor=0;
            assert(addUpgrade39(q,&used,&shown,&car));
            assert(used==1&&shown==1&&!memcmp(q,&car,sizeof car));
            assert(!addUpgrade39(q,&used,&shown,&car)&&used==1&&shown==1);
            assert(!startUpgrade39(q,&used,&shown,&cursor,&car));
            cursor=1;
            assert(startUpgrade39(q,&used,&shown,&cursor,&car)&&cursor==0&&used==1&&shown==1);
            RewardPage other[]={{9},{7},{2},{5}};
            memcpy(q,other,sizeof other);used=shown=4;
            assert(addUpgrade39(q,&used,&shown,&car)&&used==5&&shown==5);
            assert(!memcmp(q+1,other,sizeof other)&&!memcmp(q,&car,sizeof car));
            memset(q,0,sizeof q);used=shown=NoticeLimit-1;
            assert(!addUpgrade39(q,&used,&shown,&car)&&used==NoticeLimit-1);
            shown=0;assert(!addUpgrade39(q,&used,&shown,&car));
        }
        // Winning a different card with the same model cannot grant it twice.
        for(int alt=0;alt<NR;alt++)if(alt!=e&&races[alt].car==r.car){
            Save save={SaveFormat};Unlocks before,after;
            prize(&save,e,r,1);prize(&save,alt,races[alt],3);compute(&save,&before);
            RaceReward earned=eventReward(&before,e,3);
            prize(&save,e,r,3);compute(&save,&after);
            assert(!upgradedCar39(earned,after.car[r.car]));shared++;
        }
    }
    for(int j=0;j<NC;j++)assert(seen[j]);
    assert(shared>0);
    printf("FC39 vehicle notices: %d cars, %d results, %d upgrades, %d duplicate-card pairs OK\n",NC,attempts,upgrades,shared);
}
static void rewardTests(void){
    upgradeTests39();
    const wchar_t *names[]={L"FACILE",L"MEDIO",L"DIFFICILE"};
    const wchar_t *grades[]={L"",L"FACILE",L"FACILE / MEDIO",L"FACILE / MEDIO / DIFFICILE"};
    assert(!strcmp(cars[races[2].car].id,"F100_1956")&&races[2].mode==10&&
        !strcmp(tracks[races[2].track].id,"DESA"));
    assert(!strcmp(extraRewardIcon(8),"BOOST")&&!strcmp(extraRewardIcon(9),"OVERT")&&
        !strcmp(extraRewardIcon(10),"RELAY")&&!strcmp(extraRewardIcon(11),"DRIFT")&&!extraRewardIcon(4));
    for(int i=0;i<NR;i++)for(int lvl=1;lvl<=3;lvl++)for(int standard=0;standard<2;standard++){
        Race r=races[i];Save s={SaveFormat};Unlocks u;
        if(standard)prize(&s,0,races[0],3);
        compute(&s,&u);
        RaceReward before=eventReward(&u,i,lvl);
        if(r.mode>=8)assert(!before.oldMode);
        if(i==2)assert(!before.oldCar);
        wchar_t out[64];gradeCaption(out,before.level,names);
        assert(!wcscmp(out,grades[lvl]));
        prize(&s,i,r,lvl);compute(&s,&u);
        assert(u.car[r.car]>=lvl&&u.mode[r.mode]>=lvl&&available(&u,r,-1)>=lvl);
        if(r.mode>=8)assert(u.mode[4]==standard*3);
        RaceReward again=eventReward(&u,i,lvl);
        assert(again.oldCar>=lvl&&again.oldMode>=lvl);
        prize(&s,i,r,1);compute(&s,&u);
        assert(u.car[r.car]>=lvl&&u.mode[r.mode]>=lvl&&validSave(&s));
    }
    puts("73 races x 3 grades x 2 Racing states: actual car, mode, cumulative levels and replay OK.");
}
static void challengeNoticeTests(void){
    NewChallenges n={0};
    /* Reproduce the Explorer victory after Ford '49 and F-100, all Easy. */
    Save s={SaveFormat};Unlocks u;
    s.won[1]=s.won[2]=1;
    compute(&s,&u);assert(openRace(&u,18));captureOpen(&n,&u);
    prize(&s,18,races[18],1);compute(&s,&u);findOpened(&n,&u);
    assert(n.count==2&&n.events[0]==5&&n.events[1]==28);
    RewardPage q[10]={{1},{9},{7},{5}};
    DWORD used=4,shown=4;
    assert(insertChallenges(&n,q,&used,&shown)==2);
    assert(used==6&&shown==used&&q[0].kind==1&&q[1].kind==9&&q[2].kind==7&&q[5].kind==5);
    assert(!strcmp(q[3].picture[0],"X14D")&&!strcmp(q[4].picture[0],"F10065D"));
    assert(!wcscmp((wchar_t*)q[3].value[1],L"1973 ESCORT RS2000"));
    assert(!wcscmp(n.subtitle[0],L"Eliminazione - Logging Company (INVERSO)"));
    assert(!insertChallenges(&n,q,&used,&shown)&&used==6);
    captureOpen(&n,&u);prize(&s,18,races[18],1);compute(&s,&u);findOpened(&n,&u);
    assert(!n.count);
    /* In all three careers each of the 70 initially locked cards is
       announced once, including credit/row overlaps and the final race. */
    int peak=0;
    for(int grade=1;grade<=3;grade++){
        Save run={SaveFormat};int seen[NR]={0};
        compute(&run,&u);
        for(int e=0;e<NR;e++){
            assert(openRace(&u,e));captureOpen(&n,&u);
            prize(&run,e,races[e],grade);compute(&run,&u);findOpened(&n,&u);
            peak=max(peak,n.count);
            memset(q,0,sizeof q);used=shown=0;
            assert(insertChallenges(&n,q,&used,&shown)==n.count&&used==shown&&used==n.count);
            for(int j=0;j<n.count;j++){
                int idx=n.events[j];Race r=races[idx];
                assert(idx>=3&&!seen[idx]++&&openRace(&u,idx));
                assert(q[j].kind==2&&q[j].items==1&&!q[j].choice&&q[j].label[1]==ChallengeTag);
                assert(q[j].value[1]==(DWORD)cars[r.car].name&&q[j].picture[0]==matrixArt[r.car]);
                assert(wcsstr(n.subtitle[j],tracks[r.track].name)&&wcsstr(n.subtitle[j],modes[r.mode]));
                assert(!!wcsstr(n.subtitle[j],L"(INVERSO)")==r.rev);
                assert(idx!=NR-1||e==NR-2);
            }
        }
        for(int i=0;i<NR;i++)assert(seen[i]==(i>=3));
    }
    assert(peak<=4);
    Save better={SaveFormat};better.won[0]=1;compute(&better,&u);captureOpen(&n,&u);
    prize(&better,0,races[0],3);compute(&better,&u);findOpened(&n,&u);
    assert(n.count==2&&n.events[0]==4&&n.events[1]==5);
    used=shown=9;assert(!insertChallenges(&n,q,&used,&shown)&&used==9&&shown==9);
    printf("Challenge notices: Explorer, replay, grade improvement, 3 x 70 distinct cards, peak %d and queue bounds OK\n",peak);
}
static void trackNoticeTests(void){
    TrackNotice art;
    int seen[NT][2]={0},distinct=0;
    for(int e=0;e<NR;e++){
        Race r=races[e];
        int course=tracks[r.track].course;
        if(!seen[r.track][r.rev]++)distinct++;
        for(int level=1;level<=3;level++)for(int donor=0;donor<2;donor++){
            Save save={SaveFormat};Unlocks before,after;
            save.previousLayoutRewards[r.track][!r.rev]=3;
            compute(&save,&before);
            RaceReward first=eventReward(&before,e,level);
            assert(!first.oldLayout);
            RewardPage q[10]={{1},{7},{5}};
            DWORD used=3,shown=3;
            if(donor){
                q[3]=q[2];q[2]=q[1];q[1]=(RewardPage){9};q[1].items=1;
                q[1].value[0]=42;used=shown=4;
            }
            int added=bindTrackNotice(&art,q,&used,&shown,r,first.oldLayout);
            if(!course&&donor){
                assert(!added&&used==shown&&used==4);
                assert(q[1].kind==9&&q[1].value[0]==42&&!q[1].label[1]);
                continue;
            }
            if(!course)assert(!strcmp(art.picture,trackArt[r.track]));
            assert(added&&used==4&&shown==4&&q[0].kind==1&&q[1].kind==9&&q[2].kind==7&&q[3].kind==5);
            assert(q[1].items==1&&q[1].label[1]==TrackTag&&!q[1].value[0]);
            assert(!_wcsicmp((wchar_t*)q[1].value[1],tracks[r.track].name));
            assert(!wcscmp((wchar_t*)q[1].picture[1],r.rev?L"SENSO INVERSO":L"SENSO NORMALE"));
            if(e==6)assert(!wcscmp(art.title,L"LOST VILLAGE")&&!strcmp(art.picture,"F20_15F"));
            prize(&save,e,r,level);compute(&save,&after);
            RaceReward repeat=eventReward(&after,e,3);
            assert(repeat.oldLayout==level);
            assert(!bindTrackNotice(&art,q,&used,&shown,r,repeat.oldLayout));
            assert(used==3&&shown==3&&q[1].kind==7&&q[2].kind==5&&!q[3].kind);
            assert(!bindTrackNotice(&art,q,&used,&shown,r,repeat.oldLayout)&&used==3);
        }
    }
    assert(distinct==2*NT);
    /* Route 50 is already unlocked in native FR2. Reproduce FC01's
       car + mode queue, then the opposite direction with no other award. */
    for(int reverseFirst=0;reverseFirst<=1;reverseFirst++){
        Save pilot={SaveFormat};Unlocks u;
        for(int pass=0;pass<4;pass++){
            int rev=reverseFirst^(pass&1),id=rev?0:3;
            Race route=races[id];
            assert(!strcmp(tracks[route.track].id,"BAYA")&&route.rev==rev);
            compute(&pilot,&u);
            RaceReward first=eventReward(&u,id,pass<2?1:3);
            prize(&pilot,id,route,first.level);
            RewardPage pages[NoticeLimit]={{1},{7}};
            DWORD count=pass?0:2,shown=count;
            int result=bindTrackNotice(&art,pages,&count,&shown,route,first.oldLayout);
            assert(result==(pass<2)&&count==shown);
            assert(count==(pass==0?3:pass==1?1:0));
            if(!result)continue;
            RewardPage *track=&pages[pass==0?1:0];
            assert(track->kind==9&&track->label[1]==TrackTag);
            assert(!strcmp(track->picture[0],"Bay_A")&&!wcscmp((wchar_t*)track->value[1],L"ROUTE 50"));
            assert(!wcscmp((wchar_t*)track->picture[1],rev?L"SENSO INVERSO":L"SENSO NORMALE"));
            if(!pass)assert(pages[0].kind==1&&pages[2].kind==7);
        }
    }
    puts("Route 50 FC01/FC04: both orders, first award, empty queue, replay and grade improvement OK.");
    Race lost=races[6];
    RewardPage q[10]={{1},{7}};
    DWORD used=2,shown=2;
    assert(bindTrackNotice(&art,q,&used,&shown,lost,0));
    NewAwards both={2,1};MedalArt medals[7]={0};NewChallenges next={0};
    next.count=4;
    assert(appendAwards(&both,q,&used,&shown,medals)==2);
    assert(insertChallenges(&next,q,&used,&shown)==4);
    assert(used==9&&shown==9&&q[1].kind==9&&q[3].kind==2&&q[7].kind==5&&q[8].kind==5&&!q[9].kind);
    puts("16 original + 14 imported tracks x both directions, donor independence, repeats and 9+1 pages OK.");
}
static void progressionNoticeTests(void){
    MedalArt art[7]={0};
    for(int r=1;r<7;r++){art[r].name=100+r;sprintf_s(art[r].icon,16,"Rank%d",r);}
    Save s={SaveFormat};Unlocks u;compute(&s,&u);
    int medals=0,tokens=0;
    for(int points=0;points<=219;points++){
        int goal=1+(points>=11)+(points>=32)+(points>=69)+(points>=140);
        assert(careerRank(&u)==goal&&u.challengePoints==points);
        assert(careerRankPercent(&u)>=0&&careerRankPercent(&u)<=99);
        if(gradePoints[goal]==points)assert(careerRankPercent(&u)==0);
        if(points==219)break;
        int e=points%NR,old=s.won[e];NewAwards awards;
        prize(&s,e,races[e],old+1);compute(&s,&u);
        findAwards(&awards,goal,old,e,&s,&u);
        medals+=!!awards.medal;tokens+=awards.token;
        assert(!!awards.medal==(careerRank(&u)>goal));
        if(awards.token)assert(s.won[e]==3);
        findAwards(&awards,careerRank(&u),s.won[e],e,&s,&u);
        assert(!awards.medal&&!awards.token);
    }
    assert(tokens==28&&medals==4&&careerRank(&u)==5&&careerRankPercent(&u)==99);
    creditCups(&u,4095);assert(careerRank(&u)==6&&careerRankPercent(&u)==100);
    Save mixed={SaveFormat};
    mixed.previousCredits=219;
    prize(&mixed,1,races[1],3);prize(&mixed,4,races[4],3);
    prize(&mixed,18,races[18],3);prize(&mixed,60,races[60],2);
    compute(&mixed,&u);assert(u.challengePoints==11&&careerRank(&u)==2);
    prize(&mixed,60,races[60],1);compute(&mixed,&u);assert(u.challengePoints==11);
    for(int f=0;f<SeriesCount;f++)for(int k=0;k<TokensPerSeries;k++){
        Save partial={SaveFormat};NewAwards a;int e=series[f].event[k]-1;
        for(int i=0,n=0;n<3;i++)if(i!=e){prize(&partial,i,races[i],3);n++;}
        compute(&partial,&u);assert(careerRank(&u)==1);
        prize(&partial,e,races[e],3);compute(&partial,&u);
        findAwards(&a,1,0,e,&partial,&u);
        assert(a.token&&a.medal==2);
        char name[16];sprintf_s(name,16,"HD_%s%d",series[f].token,k+1);
        assert(!strcmp(a.picture,name)&&wcsstr(a.title,L"GETTONE"));
        RewardPage q[10]={0};q[0].kind=1;q[1].kind=9;q[2].kind=7;
        DWORD used=3,shown=3;
        assert(appendAwards(&a,q,&used,&shown,art)==2&&used==5);
        assert(!appendAwards(&a,q,&used,&shown,art));
        NewChallenges n={0};n.count=4;
        assert(insertChallenges(&n,q,&used,&shown)==4&&used==9&&shown==9);
        assert(q[7].kind==5&&q[7].label[0]==102&&!q[7].label[1]);
        assert(q[8].kind==5&&q[8].label[1]==TokenTag&&q[8].items==1);
        assert(!strcmp(q[8].picture[0],name)&&q[8].value[1]==(DWORD)a.title&&!q[9].kind);
        findAwards(&a,2,3,e,&partial,&u);assert(!a.medal&&!a.token);
    }
    puts("219 points, 4 promotions, 28 first-time token pages and simultaneous 9+1 rewards OK.");
}
static void starterMenuTest(void){
    assert(usable&&!dirty&&!unlock.complete&&!unlock.credits);
    unsigned mask=0;
    for(int t=1;t<=THEMES;t++){
        Entry all[NR],row[8];
        int n=listEntries(t,all),count=pageEntries(all,n,0,row);
        for(int i=0;i<count;i++){
            if(row[i].kind!=EVENT)continue;
            int id=row[i].id;
            assert(!entryAvailable(NULL,row[i]));
            assert(entryAvailable(&unlock,row[i])==(id<3));
            if(id<3){
                assert(!i&&t==(id==0?9:id==1?3:5));
                mask|=1u<<id;
                assert(challengeSurfaceAllowed(races[id]));
                assert(!available(&unlock,races[id],-1));
            }
        }
    }
    assert(mask==7&&!unlock.expert&&!unlock.allRewards);
}
static void leaveStorage(void){
    assert(!dirty);
    if(lockFile!=INVALID_HANDLE_VALUE)CloseHandle(lockFile);
    lockFile=INVALID_HANDLE_VALUE;slot=-1;usable=missingCareer=0;
}
static void freshInstallTests(void){
    leaveStorage();
    memset(baseTrophies,0,sizeof baseTrophies);memset(baseCups,0,sizeof baseCups);
    memset(baseShields,0,sizeof baseShields);
    wchar_t game[MAX_PATH],programs[MAX_PATH],user[MAX_PATH],personal[MAX_PATH],saved[MAX_PATH],file[MAX_PATH];
    assert(GetFullPathNameW(L"Program Files (x86)",MAX_PATH,programs,NULL)&&ensureDir(programs));
    assert(GetFullPathNameW(L"Local data",MAX_PATH,user,NULL)&&ensureDir(user));
    assert(GetFullPathNameW(L"Personal",MAX_PATH,personal,NULL)&&ensureDir(personal));
    assert(SetEnvironmentVariableW(L"LOCALAPPDATA",user)&&SetEnvironmentVariableW(L"ProgramFiles(x86)",programs));
    assert(childPath(game,programs,L"Ford Racing 2")&&ensureDir(game));
    wchar_t directionsPath[MAX_PATH];
    assert(virtualDirections40(L"C:\\Local",L"C:\\Program Files (x86)\\Game"));
    assert(directionPath40(directionsPath,1)&&!wcscmp(directionsPath,
        L"C:\\Local\\VirtualStore\\Program Files (x86)\\Game\\SAVEDATA\\FR2Collection311\\Directions2.dat"));
    assert(initCareerStorage(game)&&localCareer);
    wcscpy_s(saved,MAX_PATH,storeDir);
    assert(selectSlot(0,0));starterMenuTest();
    for(int p=0;p<3;p++){
        resetPilot(p);starterMenuTest();
        assert(selectSlot(p,0));starterMenuTest();
        pathFor(file,L"dat");assert(GetFileAttributesW(file)!=INVALID_FILE_ATTRIBUTES);
        prize(&progress,p,races[p],p+1);dirty=1;assert(saveNow());
    }
    assert(GetFileAttributesW(gameStore)==INVALID_FILE_ATTRIBUTES);
    leaveStorage();
    assert(initCareerStorage(game)&&localCareer&&!wcscmp(saved,storeDir));
    for(int p=0;p<3;p++)assert(selectSlot(p,0)&&unlock.complete==1&&progress.won[p]==p+1);
    resetPilot(1);starterMenuTest();
    assert(selectSlot(0,0)&&progress.won[0]==1&&selectSlot(2,0)&&progress.won[2]==3);
    leaveStorage();
    assert(initCareerStorage(personal)&&!localCareer&&selectSlot(1,0));starterMenuTest();
    prize(&progress,1,races[1],3);dirty=1;assert(saveNow());
    pathFor(file,L"dat");leaveStorage();
    /* Move permission boundary around the existing copy. Read its old
       pilot once, but local resets take precedence at the next launch. */
    assert(SetEnvironmentVariableW(L"ProgramFiles(x86)",personal));
    assert(initCareerStorage(personal)&&localCareer&&wcscmp(saved,storeDir));
    assert(selectSlot(1,0)&&progress.won[1]==3);
    resetPilot(1);starterMenuTest();leaveStorage();
    assert(SetEnvironmentVariableW(L"ProgramFiles(x86)",programs));
    assert(initCareerStorage(personal)&&localCareer&&selectSlot(1,0));starterMenuTest();
    FILE *old=_wfopen(file,L"rb");Save intact;
    assert(old&&fread(&intact,sizeof intact,1,old)==1&&intact.won[1]==3&&!fclose(old));
    leaveStorage();
    assert(initCareerStorage(game)&&selectSlot(1,0));starterMenuTest();leaveStorage();
    puts("Fresh and overwritten pilots: 3 starters in 3 native groups, 3 slots, protected and writable installations, legacy and isolation OK");
}
static void prizeTests40(void){
    for(int pass=0;pass<2;pass++){
        Save s={SaveFormat};Unlocks u;compute(&s,&u);
        int totals[4]={0};
        for(int level=pass?3:1;level<=3;level++)for(int i=0;i<NR;i++){
            int e=pass?NR-1-i:i;
            Unlocks old=u;
            prize(&s,e,races[e],level);compute(&s,&u);
            Notices40 a;
            detect40(&a,&old.awards,old.challengeTrophy,&u);
            RewardPage q[10]={0};
            DWORD used=9,shown=9,cursor=0;
            q[8].kind=7;
            int first=append40(&a,q,&used,&shown,&cursor);
            assert(first==!!a.count&&q[8].kind==7&&used==shown&&used==9+first);
            assert(!append40(&a,q,&used,&shown,&cursor));
            if(first){
                assert(q[9].kind==5&&q[9].items==1&&q[9].label[1]==TokenTag);
                assert(q[9].value[1]==(DWORD)a.entries[0].title&&q[9].picture[0]==a.entries[0].picture);
                cursor=shown;
                assert(append40(&a,q,&used,&shown,&cursor)==a.count-first);
                if(a.count>1)assert(!cursor&&used==a.count-1);
            }
            for(int j=0;j<a.count;j++){
                Prize40 *p=a.entries+j;
                assert(p->title[0]&&heading40(p->type)[0]);
                if(p->type==Shield40)assert(!strncmp(p->picture,"HD_SHD_",7)&&level==(pass?3:1));
                else if(p->type==Competition40)assert(!strncmp(p->picture,"HD_CMP_",7)&&level==(pass?3:2));
                else assert(p->type==Trophy40&&!strcmp(p->picture,"Chall")&&level==3);
                totals[p->type]++;
            }
            assert(a.next==a.count);
            detect40(&a,&u.awards,u.challengeTrophy,&u);assert(!a.count);
        }
        assert(totals[Shield40]==7&&totals[Competition40]==14&&totals[Trophy40]==1);
        Awards empty={0};Notices40 all;
        detect40(&all,&empty,0,&u);assert(all.count==22);
        RewardPage pages[11]={0};pages[10].kind=42;
        DWORD shown=10,used=10,cursor=2;
        assert(!append40(&all,pages,&used,&shown,&cursor)&&!all.next);
        for(int j=0;j<3;j++){
            cursor=shown;
            assert(append40(&all,pages,&used,&shown,&cursor)==(j==2?2:10));
            assert(!cursor&&used==shown&&pages[10].kind==42);
        }
        assert(pages[1].value[0]==Trophy40&&!append40(&all,pages,&used,&shown,&cursor));
    }
    puts("73 events: gradual and direct Hard, 7 badges, 14 competition cups, one Challenge trophy, repeat and queue overflow OK.");
}
int main(void){
    for(int e=0;e<NR;e++)for(int lvl=1;lvl<=4;lvl++)
        assert(driftGrade38(e,races[e],lvl)==(e==68?lvl:0));
    assert(!strcmp(cars[races[68].car].id,"X14")&&!strcmp(tracks[races[68].track].id,"PACA")&&races[68].rev==1);
    assert(!driftGrade38(-1,races[68],3)&&!driftGrade38(68,races[68],5));
    puts("OK FC69: Escort RS2000, White Sands reverse, career level isolated across all 73 events");
    for(fcTestLanguage=0;fcTestLanguage<9;fcTestLanguage++){
        for(unsigned j=0;j<ARRAYSIZE(fcLabels);j++)
            assert(fcText(fcLabels[j][3])[0]&&!wcscmp(fcText(fcLabels[j][3]),fcLabels[j][fcTestLanguage]));
        for(int i=0;i<NR;i++){
            DetailLines dl;
            eventLines(races[i],&dl);
            assert(dl.mode[0]&&dl.track[0]&&dl.car[0]);
        }
    }
    fcTestLanguage=3;
    prizeTests40();
    puts("OK FC 0.8.40 multilingual text and race menus, nine languages");
    for(int id=0;id<NC;id++){
        const char *s=vehiclePrize(id,"original");
        if(id<35)assert(!strcmp(s,"original"));
        else {char name[16];sprintf_s(name,sizeof name,"F16%s",cars[id].id);assert(!strcmp(s,name));}
    }
    for(int f=0;f<SeriesCount;f++)for(int k=0;k<TokensPerSeries;k++){
        char path[40],expected[40];
        sprintf_s(expected,sizeof expected,"TROPHY2\\HD_%s%d",series[f].token,k+1);
        tokenDetail(FirstTokens+k,f,path,sizeof path);
        assert(!strcmp(path,expected));
    }
    int timed=0;
    for(int i=0;i<NR;i++){
        DetailLines lines;
        Race r=races[i];eventLines(r,&lines);
        assert(*lines.car&&*lines.track&&*lines.mode);
        assert(wcslen(lines.car)<=24&&wcslen(lines.track)<=25&&wcslen(lines.mode)<=18);
        assert((wcsstr(lines.track,L" (")!=NULL)==!!r.rev);
        assert(!wcspbrk(lines.car,L"abcdefghijklmnopqrstuvwxyz"));
        assert(!wcspbrk(lines.track,L"abcdefghijklmnopqrstuvwxyz"));
        assert(!wcspbrk(lines.mode,L"abcdefghijklmnopqrstuvwxyz"));
        if(r.mode==6){assert(!wcscmp(lines.mode,L"SFIDA A TEMPO"));timed++;}
    }
    assert(timed==6);
    for(int page=SeriesShields;page<EndCareerPages;page++)for(int i=0;i<SeriesCount;i++){
        char row[40],detail[40],expected[40];
        awardPath(page,i,row,sizeof row);awardDetail(page,i,detail,sizeof detail);
        const char *leaf=strrchr(row,'\\')+1;
        sprintf_s(expected,sizeof expected,"TROPHY2\\HD_%s",!strncmp(leaf,"TOK_",4)?leaf+4:leaf);
        assert(!strcmp(detail,expected));
    }
    puts("73 native detail cards, 6 SFIDA A TEMPO and 49 separate large trophy paths OK.");
    trackNoticeTests();
    progressionNoticeTests();
    difficultyTests();
    challengeNoticeTests();
    rewardTests();
    themeProgressTests();
    menuAwardTests();seriesMenuTests();importedTests();finalAwardTests();
    summaryTests();
    Save s={SaveFormat};Unlocks u;compute(&s,&u);
    assert(!u.complete&&!u.allRewards&&!u.expert&&validSave(&s));
    for(int i=0;i<NR;i++)assert(openRace(&u,i)==(i<3));
    Race first=races[0];assert(first.rev&&first.mode==4);
    assert(!available(&u,first,-1)&&!available(&u,first,first.car));
    prize(&s,0,first,3);compute(&s,&u);assert(u.credits==3&&u.car[first.car]==3);
    assert(available(&u,first,first.car)==3);
    first.rev=0;assert(!available(&u,first,-1));
    for(int i=0;i<NR;i++){assert(openRace(&u,i));prize(&s,i,races[i],1);compute(&s,&u);}
    assert(u.allRewards&&!u.legend&&!u.challengeTrophy&&!u.expert);
    for(int i=0;i<NR;i++)prize(&s,i,races[i],3);
    compute(&s,&u);assert(u.credits==NR*3&&u.expert&&!u.legend);
    for(int t=0;t<NT;t++)for(int m=0;m<NM;m++)for(int d=0;d<2;d++){
        Race r=freeRace(0,t,m,d,0);assert(available(&u,r,-1)==4);
        assert((available(&u,r,0)>0)==splitMode(m));prize(&s,-1,r,1);}
    compute(&s,&u);assert(u.expert&&!u.cupCredits);creditCups(&u,4095);assert(u.expert&&available(&u,first,-1)==4);
    assert(validSave(&s));s.won[4]=9;assert(!validSave(&s));
    distributionTests();separationTests();gridTests();eliminationTests();duelTests();pointsTests();menuTests();profileTests();nativeProfileTests();freshInstallTests();
    puts("Career progression, difficulty, directions, split-screen, trophies and LAN gates: OK");
    return 0;
}

