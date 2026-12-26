#pragma once
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "Lingue.h"
typedef struct {const char *id;const wchar_t *name;const char *donor;int group,theme;} Car;
typedef struct {const char *id;const wchar_t *name;const char *donor;int course,offroad;} Track;
typedef struct {int car,track,mode,rev,laps,bots;} Race;
#include "catalog.h"
#define NC ((int)(sizeof cars/sizeof *cars))
#define NT ((int)(sizeof tracks/sizeof *tracks))
#define NR ((int)(sizeof races/sizeof *races))
#define NM 12
enum { LegacyModes=11, DriftMode=11 };
// Supply the current career difficulty only for solo off-road Drift.
// The expansion owns the clock, target and scoring for all menus.
static int driftGrade38(int event,Race r,int level){
    return event>=0&&event<NR&&r.mode==DriftMode&&r.track>=0&&r.track<NT&&
           tracks[r.track].offroad&&level>=1&&level<=4?level:0;
}
#define THEMES 16
#define ORIGINAL_THEMES 7
#define EXTRA_THEMES (THEMES-ORIGINAL_THEMES)
static const wchar_t *modes[NM]={L"Inseguimento",L"Tecniche di guida",L"Eliminazione",L"Traiettoria",L"Gara standard",L"Fuori Secondi",L"SFIDA A TEMPO",L"Duello",L"Turbo",L"Sorpasso",L"Staffetta",L"DRIFT"};
static const char *grammar[]={"CATCH","DRIVING_SKILLS","ELIMINATION","RACELINE","RACING","SMASH","TIMEATTACK","VERSUS"};
static const wchar_t *themes[THEMES]={L"Leggende viventi",L"Stelle del cinema",L"SVT",L"Concept",L"Personalizzate",L"Fuoristrada",L"Stock Car",L"Storiche",L"Americane",L"Pick-up",L"Coupé",L"Sfida globale",L"Focus vs GT",L"Rally e pick-up",L"Le dimensioni contano",L"Il mondo GT"};
static const wchar_t *levels[]={L"Bloccata",L"Facile",L"Medio",L"Difficile",L"Super difficile"};
static const wchar_t *dirs[]={L"Normale",L"Inverso"};
enum { Format085=0x46430206, Format0819=0x46430207, Format0824=0x46430208, Format0826=0x46430209, Format0827=0x4643020A, Format0828=0x4643020B, Format0829=0x4643020C, Format0830=0x4643020D, Format0832=0x4643020E, Format0833=0x4643020F, Format0834=0x46430210, Format0835=0x46430211, Format0836=0x46430212, SaveFormat=0x46430213 };
typedef struct {
    DWORD format;
    BYTE won[NR],emblems[NT][LegacyModes],noticesShown;
    BYTE previousCarRewards[NC],previousLayoutRewards[NT][2],previousModeRewards[LegacyModes];
    WORD previousShields,previousCredits;
    /* Former tail padding. An old event result is not a Drift victory. */
    BYTE driftGrade,legacyCup;
} Save;
C_ASSERT(sizeof(Save)==544);
#include "Premi.h"
typedef struct {Awards awards;int credits,complete,finalWon,cupCredits,allRewards,expert,legend,challengeTrophy,collectionTrophy;BYTE car[NC],layout[NT][2],mode[NM],theme[THEMES],themeOpen[NR];int challengePoints;} Unlocks;
/* Read-only completion credit for the career rank. Pre-0.8.11 saves
   keep their old bytes intact. A partial set is never combined across stores. */
static void creditCups(Unlocks *u,unsigned mask){
    u->cupCredits|=mask;
    u->collectionTrophy=u->cupCredits==((1u<<NM)-1);
    u->legend=u->challengeTrophy&&u->collectionTrophy;
}
static unsigned legacyCredits(const Save *s){
    unsigned mask=s->legacyCup?1u<<DriftMode:0;
    for(int m=0;m<LegacyModes;m++){
        int t=0;
        while(t<NT&&s->emblems[t][m]==3)t++;
        if(t==NT)mask|=1u<<m;
    }
    return mask;
}
static int modeAllowed(const Unlocks *u,int mode){
    return u&&mode>=0&&mode<NM&&u->mode[mode]>0;
}
static int canConfirm(const Unlocks *u,int mode,int extra){
    if(mode==4&&extra>=1&&extra<=4)mode=7+extra;
    return modeAllowed(u,mode);
}
/* For the swapped cards the best event grade can belong to a different
   mode. Store the actual mode grades separately in the existing reward table. */
enum { GT70Event=35-1, TempleEvent=63-1, VolcanoEvent=64-1 };
/* FC63/64 keep their best race grades. Credit the actual vehicle at the time of each win. */
static int swappedCarCard(int event){return event==TempleEvent||event==VolcanoEvent;}
static int mode0836(int event){
    switch(event+1){
        case 67:return 3; // Racing Line
        case 68:return 4; // Standard Race
        default:return races[event].mode;
    }
}
static int mode0835(int event){
    switch(event+1){
        case 14:return 1; // Driving Skills
        case 67:return 7; // Duel
        default:return mode0836(event);
    }
}
// FC40 and FC50 exchanged modes in 0.8.34, then FC04 and FC40 in 0.8.35.
// For saves through 0.8.33, FC40 was still Standard Race.
static int mode0833(int event){
    switch(event+1){
        case 4:return 8;
        case 40:return 4;
        case 50:return 0;
        default:return mode0835(event);
    }
}
static int mode0832(int event){
    switch(event+1){
        case 45:case 71:return 7;
        case 53:return 0;
        default:return mode0833(event);
    }
}
static int swappedModeCard(int event){
    return event==GT70Event||event==TempleEvent||event==VolcanoEvent||mode0832(event)!=races[event].mode||mode0836(event)!=races[event].mode;
}
static void compute(const Save *s,Unlocks *u){
    memset(u,0,sizeof *u);memset(u->theme,1,sizeof u->theme);
    /* Each event has its own best result, including repeat cars and
       reverse layouts. Legacy credits, cups and aggregated rewards do not count. */
    int hardWins=0;
    for(int i=0;i<NR;i++){int n=s->won[i];Race r=races[i];
        if(n==3)hardWins++;
        if(!n){u->theme[eventThemes[i]]=0;continue;}
        u->credits+=n;u->complete++;
        if(!swappedCarCard(i))u->car[r.car]=max(u->car[r.car],n);
        if(!swappedModeCard(i))u->mode[r.mode]=max(u->mode[r.mode],n);
        u->layout[r.track][r.rev]=max(u->layout[r.track][r.rev],n);
    }
    u->mode[DriftMode]=s->driftGrade;
    for(int m=0;m<LegacyModes;m++)u->mode[m]=max(u->mode[m],s->previousModeRewards[m]);
    /* The menu groups events by theme, not by their catalogue numbers.
       Keep the credit unlocks and also open the next card in the same row.
       This is derived from wins, so existing careers need no conversion. */
    int previous[THEMES]={0};
    for(int i=0;i<NR-1;i++){
        int theme=eventThemes[i];
        u->themeOpen[i]=s->won[i]!=0||previous[theme];
        previous[theme]=s->won[i]!=0;
    }
    u->finalWon=s->won[NR-1]!=0;
    u->challengePoints=u->credits; /* best per event, before legacy unlock credits */
    u->credits=max(u->credits,s->previousCredits);
    for(int c=0;c<NC;c++)u->car[c]=max(u->car[c],s->previousCarRewards[c]);
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++)
        u->layout[t][d]=max(u->layout[t][d],s->previousLayoutRewards[t][d]);
    for(int i=0;i<THEMES;i++)if(s->previousShields&(1u<<i))u->theme[i]=1;
    int low=3;
    for(int i=0;i<NC;i++)low=min(low,u->car[i]);
    for(int m=0;m<NM;m++)low=min(low,u->mode[m]);
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++)low=min(low,u->layout[t][d]);
    u->allRewards=low>0;
    computeAwards(s,&u->awards);
    u->challengeTrophy=u->complete==NR&&low==3&&earnedImports(&u->awards)==ImportedCount;
    u->expert=hardWins==NR;
    creditCups(u,legacyCredits(s));
}
enum { ChallengeAward=1, CollectionAward=2, FinalAward=4 };
static int earnedAwards(const Unlocks *u){
    return (u->challengeTrophy?ChallengeAward:0)|(u->collectionTrophy?CollectionAward:0)|(u->legend?FinalAward:0);
}
static int nextNotice(const Save *s,const Unlocks *u){
    int pending=earnedAwards(u)&~s->noticesShown;
    if(pending&ChallengeAward)return ChallengeAward;
    if(pending&CollectionAward)return CollectionAward;
    return pending&FinalAward;
}
/* Scale the original 0/5/15/32/65/102 curve to 73 x 3 points.
   Only the two career trophies can award the final medal. */
static const int gradePoints[]={0,0,11,32,69,140,NR*3};
static int careerRank(const Unlocks *u){
    if(u->legend)return 6;
    int rank=1;
    while(rank<5&&u->challengePoints>=gradePoints[rank+1])rank++;
    return rank;
}
static float careerRankPercent(const Unlocks *u){
    int rank=careerRank(u);
    if(rank==6)return 100.0f;
    float percent=100.0f*(u->challengePoints-gradePoints[rank])/(gradePoints[rank+1]-gradePoints[rank]);
    return min(percent,99.0f);
}
static int trophyCount(const Save *s,const Unlocks *u){
    int n=earnedImports(&u->awards)+u->challengeTrophy+u->collectionTrophy+u->legend;
    for(int i=0;i<ORIGINAL_THEMES;i++)n+=u->theme[i];
    for(int m=0;m<NM;m++)n+=(u->cupCredits>>m)&1;
    return n;
}
/* Only the driver summary counts directions separately. The physical track
   catalogue and Collection cups still use NT circuits. */
enum { SummaryLayouts=2*NT };
typedef struct {int cars,layouts,modes;} CollectionCounts;
static CollectionCounts collectionCounts(const Unlocks *u){
    CollectionCounts counts={0};
    for(int i=0;i<NC;i++)counts.cars+=u->car[i]!=0;
    for(int t=0;t<NT;t++)for(int rev=0;rev<2;rev++)
        counts.layouts+=u->layout[t][rev]!=0;
    for(int i=0;i<NM;i++)counts.modes+=u->mode[i]!=0;
    return counts;
}
static float collectionPercent(CollectionCounts counts,int trophies,int trophyTotal){
    return 100.0f*(counts.cars+counts.layouts+counts.modes+trophies)/(NC+SummaryLayouts+NM+trophyTotal);
}
/* The campaign catalogue stores the full (Hard) starting grid. */
static int challengeSurfaceAllowed(Race r){return (cars[r.car].group==3)==tracks[r.track].offroad;}
static Race challengeRace(int event,int level){
    Race r=races[event];
    if(r.mode==2){
        r.bots=level<3?5:7;
        r.laps=(r.bots+1)/2;
    }else if(r.mode==4&&level<3)r.bots=5;
    return r;
}
static int engineMode(Race r){return r.mode>=8?5:r.mode+1;}
/* Fixed eight-character names. Setup installs each exact event/grade
   combination once, so protected installations can run without writes. */
static int raceCard(char out[9],int event,int difficulty){
    if(event<0||event>=NR||difficulty<1||difficulty>3)return 0;
    return sprintf_s(out,9,"JFC21%02d%d",event+1,difficulty)==8;
}
/* Lap numbers are sampled BEFORE FR2 increments the crossing car.
   A zero entry is inactive. Count finishers instead of using the live
   position, which may change between the timing line and the next tick. */
static int cutSize(int grid,int lap,int out){
    if((grid!=6&&grid!=8)||lap<1||lap>grid/2||out!=2*(lap-1))return 0;
    return lap==grid/2?1:2;
}
/* Only a campaign Duel owns this denominator. The numerator is FR2's
   actual number of wins, including partial results on defeat. */
static int duelResultTotal(int event,Race r,int second,int own,int original){
    if(!own||event<0||event>=NR||second>=0||r.mode!=7||races[event].mode!=7)return original;
    return r.laps;
}
/* Native HIGH.UI boards are separate from campaign mode indices.
   Never store lap records (1) or Racing Line times (4) from a challenge. */
enum { CatchBoard=2, SkillsBoard=3, SmashBoard=5, DescendingPoints=0x4ae220 };
static DWORD pointsBoard(int event,Race r,int second,int own,int engine){
    if(!own||event<0||event>=NR||second>=0||races[event].mode!=r.mode||
       engine!=engineMode(r))return 0;
    switch(r.mode){
        case 0:return CatchBoard;  /* CATCH, 4AF67A */
        case 1:return SkillsBoard; /* DRIVING_SKILLS, 4B1463 */
        case 5:return SmashBoard;  /* SMASH, 4B19C4 */
        default:return 0;
    }
}
static int pointsSubmission(int won,DWORD expected,DWORD board,DWORD group,DWORD compare){
    return won&&expected!=0&&board==expected&&group>=1&&group<=5&&compare==DescendingPoints;
}
static int crossingCut(int grid,int out,const BYTE laps[8],int crossing,int tail[2]){
    if(crossing<0||crossing>=grid||grid>8)return 0;
    int lap=laps[crossing],quota=cutSize(grid,lap,out);
    if(!quota)return 0;
    int active=0,waiting=0;
    for(int i=0;i<grid;i++){
        if(!laps[i])continue;
        active++;
        if(i==crossing||laps[i]>lap)continue;
        if(waiting==quota)return 0;
        tail[waiting++]=i;
    }
    return active==grid-out&&waiting==quota?quota:0;
}
enum { StarterCount=3 };
static int openRace(const Unlocks *u,int index){
    if(!u||index<0||index>=NR)return 0;
    if(index<StarterCount)return 1;
    if(index==NR-1)return u->finalWon||u->complete==NR-1;
    return u->themeOpen[index]||u->credits>=index-StarterCount+1;
}
static int splitMode(int m){return m==2||m==4||m==8||m==10||m==DriftMode;}
/* The race grade belongs to the selected car. Track and mode grades still
   count towards the career awards, but only gate entry in Collection. */
static int vehicleLimit(const Unlocks *u,int car,int second){
    if(car<0||car>=NC||second<-1||second>=NC)return 0;
    int n=u->car[car];
    if(second>=0)n=min(n,u->car[second]);
    return n&&u->expert?4:n;
}
static int available(const Unlocks *u,Race r,int second){
    if(!u->mode[r.mode]||!u->layout[r.track][r.rev]||(second>=0&&!splitMode(r.mode)))return 0;
    return vehicleLimit(u,r.car,second);
}
/* Snapshot the actual event, independently of native unlocks and the
   car crossing the finish line in Relay. No new fields in the save. */
typedef struct {int car,mode,oldCar,oldMode,level,oldLayout;} RaceReward;
static RaceReward eventReward(const Unlocks *u,int event,int level){
    Race r=races[event];
    RaceReward result={r.car,r.mode,u->car[r.car],u->mode[r.mode],min(level,3),u->layout[r.track][r.rev]};
    return result;
}
static const char *extraRewardIcon(int mode){
    static const char *const icons[]={"BOOST","OVERT","RELAY","DRIFT"};
    return mode>=8&&mode<NM?icons[mode-8]:NULL;
}
static void gradeCaption(wchar_t *out,int level,const wchar_t *const *labels){
    out[0]=0;
    for(int i=0;i<level&&i<3;i++){
        const wchar_t *label=labels[i]?labels[i]:fcText(levels[i+1]);
        if(wcslen(out)+(i?3:0)+wcslen(label)>63)break;
        if(i)wcscat_s(out,64,L" / ");
        wcscat_s(out,64,label);
    }
}
static void prize(Save *s,int event,Race r,int level){
    if(event<0||event>=NR||level<=0)return;
    s->won[event]=max(s->won[event],min(3,level));
    if(swappedCarCard(event)){
        int car=races[event].car;
        s->previousCarRewards[car]=max(s->previousCarRewards[car],min(3,level));
    }
    if(swappedModeCard(event)){
        int mode=races[event].mode;
        s->previousModeRewards[mode]=max(s->previousModeRewards[mode],min(3,level));
    }
    if(races[event].mode==DriftMode)s->driftGrade=max(s->driftGrade,min(3,level));
}
static int validSave(const Save *s){
    if(s->format!=SaveFormat||s->driftGrade>3||s->legacyCup>1||(s->noticesShown&~7))return 0;
    if(s->previousCredits>76*3)return 0;
    for(int c=0;c<NC;c++)if(s->previousCarRewards[c]>3)return 0;
    for(int t=0;t<NT;t++)for(int d=0;d<2;d++)if(s->previousLayoutRewards[t][d]>3)return 0;
    for(int m=0;m<LegacyModes;m++)if(s->previousModeRewards[m]>3)return 0;
    for(int i=0;i<NR;i++)if(s->won[i]>3)return 0;
    for(int t=0;t<NT;t++)for(int m=0;m<LegacyModes;m++)if(s->emblems[t][m]>3)return 0;
    return 1;
}
static Race freeRace(int car,int track,int mode,int rev,int split){
    Race r={car,track,mode,rev,3,4};
    switch(mode){case 0:r.laps=9;r.bots=5;break;case 1:case 3:case 5:r.laps=1;r.bots=0;break;
        case 6:r.laps=2;r.bots=0;break;case 7:case 2:r.laps=4;break;case 9:r.laps=2;r.bots=7;break;
        case 10:r.laps=4;r.bots=3;break;case DriftMode:r.laps=2;r.bots=0;break;}
    if(split&&r.bots)r.bots--;return r;
}
