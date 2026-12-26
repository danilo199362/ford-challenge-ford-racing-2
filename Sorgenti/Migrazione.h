enum { PreviousSaveFormat=0x46430201, Format076=0x46430202, Format077=0x46430203, Format078=0x46430204 };
typedef struct {DWORD format;BYTE won[76];BYTE emblems[NT][LegacyModes];} PreviousSave;
typedef struct {DWORD format;BYTE won[76];BYTE emblems[NT][LegacyModes];BYTE previousModeRewards[LegacyModes];BYTE noticesShown;} Save077;
typedef struct {DWORD format;BYTE won[76];BYTE emblems[NT][LegacyModes];BYTE previousModeRewards[LegacyModes];BYTE noticesShown;
    BYTE previousStockRewards[4];WORD previousShields;
} Save078;
/* FC66/67/71/72 used to award the same stock cars as FC11/22/27/17. */
static const struct {int reassigned,retained;} stockEvents[]={{65,10},{66,21},{70,26},{71,16}};
/* Frozen reward map of the 76-event campaign. */
static const struct {BYTE car,track,mode,rev,theme;} legacyEvents[76]={
    {9,0,4,1,8}, /* FC01 */
    {0,1,2,0,0}, /* FC02 */
    {18,3,10,0,5}, /* FC03 */
    {44,0,8,0,8}, /* FC04 */
    {35,7,7,0,7}, /* FC05 */
    {49,17,0,1,13}, /* FC06 */
    {56,2,5,0,11}, /* FC07 */
    {16,4,6,0,3}, /* FC08 */
    {1,8,3,0,1}, /* FC09 */
    {24,6,1,0,4}, /* FC10 */
    {31,12,5,0,6}, /* FC11 */
    {36,14,2,0,7}, /* FC12 */
    {8,15,0,0,2}, /* FC13 */
    {50,5,1,0,13}, /* FC14 */
    {47,19,9,0,10}, /* FC15 */
    {58,20,4,0,12}, /* FC16 */
    {34,13,8,0,6}, /* FC17 */
    {45,21,7,0,14}, /* FC18 */
    {17,9,8,0,5}, /* FC19 */
    {2,8,5,0,1}, /* FC20 */
    {25,22,10,0,4}, /* FC21 */
    {32,25,0,0,6}, /* FC22 */
    {10,1,1,0,2}, /* FC23 */
    {48,10,5,0,13}, /* FC24 */
    {46,23,4,0,9}, /* FC25 */
    {57,24,2,0,15}, /* FC26 */
    {33,26,9,0,6}, /* FC27 */
    {43,2,9,1,11}, /* FC28 */
    {19,11,5,0,5}, /* FC29 */
    {3,6,3,1,1}, /* FC30 */
    {26,7,4,1,0}, /* FC31 */
    {11,14,6,1,0}, /* FC32 */
    {23,16,2,0,13}, /* FC33 */
    {40,15,0,1,8}, /* FC34 */
    {55,19,8,1,15}, /* FC35 */
    {42,20,0,1,11}, /* FC36 */
    {20,18,7,0,9}, /* FC37 */
    {4,21,10,1,1}, /* FC38 */
    {27,22,9,1,3}, /* FC39 */
    {12,23,10,1,2}, /* FC40 */
    {22,27,9,0,14}, /* FC41 */
    {39,24,9,1,10}, /* FC42 */
    {54,1,8,1,11}, /* FC43 */
    {41,8,6,1,11}, /* FC44 */
    {21,28,7,0,9}, /* FC45 */
    {5,1,6,0,0}, /* FC46 */
    {28,0,1,0,3}, /* FC47 */
    {13,2,1,0,3}, /* FC48 */
    {38,6,4,0,10}, /* FC49 */
    {53,7,5,0,4}, /* FC50 */
    {15,14,1,0,1}, /* FC51 */
    {6,15,2,0,1}, /* FC52 */
    {29,19,10,0,3}, /* FC53 */
    {14,20,2,0,0}, /* FC54 */
    {37,21,10,0,8}, /* FC55 */
    {52,22,4,0,12}, /* FC56 */
    {7,23,7,0,0}, /* FC57 */
    {30,24,0,0,3}, /* FC58 */
    {51,0,3,1,14}, /* FC59 */
    {16,3,6,1,3}, /* FC60 */
    {17,4,8,1,5}, /* FC61 */
    {18,5,3,1,5}, /* FC62 */
    {19,9,3,1,5}, /* FC63 */
    {20,10,3,1,5}, /* FC64 */
    {21,11,0,1,5}, /* FC65 */
    {26,12,6,1,15}, /* FC66 */
    {8,13,8,1,8}, /* FC67 */
    {22,16,10,1,14}, /* FC68 */
    {23,17,7,0,13}, /* FC69 */
    {48,18,4,1,13}, /* FC70 */
    {30,25,9,1,12}, /* FC71 */
    {57,26,2,1,4}, /* FC72 */
    {49,27,8,1,13}, /* FC73 */
    {50,28,10,1,13}, /* FC74 */
    {16,29,7,0,3}, /* FC75 */
    {17,29,4,1,11}, /* FC76 */
};
/* Preserve rewards earned before the four reverse oval events changed cars.
   A previously completed destination theme keeps its shield. */
static void importStockRewards(Save078 *save){
    WORD affected=0;
    for(int i=0;i<4;i++){
        int e=stockEvents[i].reassigned;
        save->previousStockRewards[i]=save->won[e];
        affected|=(WORD)(1u<<legacyEvents[e].theme);
    }
    for(int e=0;e<76;e++){
        if(save->won[e])continue;
        int originalTheme=legacyEvents[e].theme;
        for(int i=0;i<4;i++)if(e==stockEvents[i].reassigned)
            originalTheme=legacyEvents[stockEvents[i].retained].theme;
        affected&=(WORD)~(1u<<originalTheme);
    }
    save->previousShields=affected;
}
static int readLegacy(HANDLE file,Save078 *save){
    DWORD size=GetFileSize(file,NULL),n=0;
    if(size==sizeof *save)
        return ReadFile(file,save,size,&n,NULL)&&n==size&&save->format==Format078;
    if(size==sizeof(Save077)){
        Save077 old;
        if(!ReadFile(file,&old,size,&n,NULL)||n!=size||
           (old.format!=Format076&&old.format!=Format077))return 0;
        memset(save,0,sizeof *save);save->format=Format078;
        memcpy(save->won,old.won,sizeof old.won);
        memcpy(save->emblems,old.emblems,sizeof old.emblems);
        memcpy(save->previousModeRewards,old.previousModeRewards,sizeof old.previousModeRewards);
        if(old.format==Format077)save->noticesShown=old.noticesShown;
        importStockRewards(save);
        return 1;
    }
    PreviousSave old;
    if(size!=sizeof old||!ReadFile(file,&old,size,&n,NULL)||n!=size||old.format!=PreviousSaveFormat)return 0;
    memset(save,0,sizeof *save);save->format=Format078;
    memcpy(save->won,old.won,sizeof old.won);
    memcpy(save->emblems,old.emblems,sizeof old.emblems);
    static const BYTE changed[][2]={
        {6,2},{7,4},{9,0},{10,10},{13,7},{14,10},{23,0},
        {26,7},{28,7},{29,10},{31,10},{38,4},{40,2},{41,0},
        {43,0},{46,4},{47,10},{49,2},{50,4},{58,0},{59,2},
        {61,10},{62,7},{63,4},{65,2},{70,0}
    };
    for(int i=0;i<sizeof changed/sizeof *changed;i++){
        int event=changed[i][0],mode=changed[i][1];
        save->previousModeRewards[mode]=max(save->previousModeRewards[mode],old.won[event]);
    }
    importStockRewards(save);
    return 1;
}


typedef struct {
    DWORD format;
    BYTE won[60],emblems[NT][LegacyModes],noticesShown;
    BYTE previousCarRewards[NC],previousLayoutRewards[NT][2],previousModeRewards[LegacyModes];
    WORD previousShields,previousCredits;
} Save079;
static const struct {BYTE car,track,mode,rev,theme;} events079[60]={
    {9,0,4,1,8}, /* FC01 */
    {0,1,2,0,0}, /* FC02 */
    {18,3,10,0,5}, /* FC03 */
    {44,0,8,0,8}, /* FC04 */
    {35,7,7,0,7}, /* FC05 */
    {49,17,0,1,13}, /* FC06 */
    {56,29,7,0,11}, /* FC07 */
    {16,4,6,0,3}, /* FC08 */
    {1,8,3,0,1}, /* FC09 */
    {24,28,10,1,4}, /* FC10 */
    {31,12,5,0,6}, /* FC11 */
    {36,14,2,0,7}, /* FC12 */
    {8,13,1,1,2}, /* FC13 */
    {50,5,1,0,13}, /* FC14 */
    {47,19,9,0,10}, /* FC15 */
    {58,20,4,0,12}, /* FC16 */
    {34,13,8,0,6}, /* FC17 */
    {45,4,1,1,14}, /* FC18 */
    {17,9,8,0,5}, /* FC19 */
    {2,2,5,0,1}, /* FC20 */
    {25,22,10,0,4}, /* FC21 */
    {32,25,0,0,6}, /* FC22 */
    {10,9,3,1,2}, /* FC23 */
    {48,10,5,0,13}, /* FC24 */
    {46,16,10,1,9}, /* FC25 */
    {57,26,2,1,15}, /* FC26 */
    {33,26,9,0,6}, /* FC27 */
    {43,10,3,1,11}, /* FC28 */
    {19,11,5,0,5}, /* FC29 */
    {3,6,3,1,1}, /* FC30 */
    {26,12,6,1,0}, /* FC31 */
    {11,14,6,1,0}, /* FC32 */
    {23,16,2,0,13}, /* FC33 */
    {40,15,0,1,8}, /* FC34 */
    {55,19,8,1,15}, /* FC35 */
    {42,17,7,0,11}, /* FC36 */
    {20,18,7,0,9}, /* FC37 */
    {4,21,10,1,1}, /* FC38 */
    {27,22,9,1,3}, /* FC39 */
    {12,18,4,1,2}, /* FC40 */
    {22,27,9,0,14}, /* FC41 */
    {39,24,9,1,10}, /* FC42 */
    {54,27,8,1,11}, /* FC43 */
    {41,8,6,1,11}, /* FC44 */
    {21,28,7,0,9}, /* FC45 */
    {5,24,2,0,0}, /* FC46 */
    {28,2,1,1,3}, /* FC47 */
    {13,5,3,1,3}, /* FC48 */
    {38,6,4,0,10}, /* FC49 */
    {53,11,0,1,4}, /* FC50 */
    {15,7,5,1,1}, /* FC51 */
    {6,15,2,0,1}, /* FC52 */
    {29,20,0,1,3}, /* FC53 */
    {14,23,8,1,0}, /* FC54 */
    {37,21,10,0,8}, /* FC55 */
    {52,1,1,1,12}, /* FC56 */
    {7,23,7,0,0}, /* FC57 */
    {30,25,9,1,3}, /* FC58 */
    {51,3,6,1,14}, /* FC59 */
    {17,29,4,1,11}, /* FC60 */
};
static int import079(HANDLE file,Save *save){
    DWORD n;Save079 old;
    if(!ReadFile(file,&old,sizeof old,&n,NULL)||n!=sizeof old||old.format!=0x46430205)return 0;
    memset(save,0,sizeof *save);save->format=SaveFormat;
    memcpy(save->emblems,old.emblems,sizeof old.emblems);
    memcpy(save->previousCarRewards,old.previousCarRewards,sizeof old.previousCarRewards);
    memcpy(save->previousLayoutRewards,old.previousLayoutRewards,sizeof old.previousLayoutRewards);
    memcpy(save->previousModeRewards,old.previousModeRewards,sizeof old.previousModeRewards);
    save->noticesShown=old.noticesShown;
    WORD shields=0xffff,credits=0;
    for(int e=0;e<60;e++){
        int level=old.won[e],c=events079[e].car,t=events079[e].track;
        int d=events079[e].rev,m=events079[e].mode;
        if(level>3)return 0;
        if(!level){shields&=(WORD)~(1u<<events079[e].theme);continue;}
        credits+=level;
        save->previousCarRewards[c]=max(save->previousCarRewards[c],level);
        save->previousLayoutRewards[t][d]=max(save->previousLayoutRewards[t][d],level);
        save->previousModeRewards[m]=max(save->previousModeRewards[m],level);
    }
    save->previousShields=old.previousShields|shields;
    save->previousCredits=max(credits,old.previousCredits);
    return 1;
}

static int mode0824(int e){
    switch(e+1){
        case 7:case 52:return 2;
        case 18:return 1;
        case 22:return 0;
        case 35:return 8;
        case 63:return 3;
        case 64:return 1;
        case 25:return 10;
        case 36:return 7;
        case 69:return 8;
        default:return mode0832(e);
    }
}
static int car0829(int event){
    if(event==TempleEvent)return races[VolcanoEvent].car;
    if(event==VolcanoEvent)return races[TempleEvent].car;
    return races[event].car;
}
static int upgrade0837(Save *save){
    /* 0.8.36 recorded FC67 mode grades separately. Its best event grade
       may come from Duel before 0.8.36 or from Racing Line. Keep both
       actual rewards, and snapshot the FC68 Standard Race win only. */
    int old=mode0836(68-1);
    save->previousModeRewards[old]=max(save->previousModeRewards[old],save->won[68-1]);
    save->format=SaveFormat;
    return validSave(save);
}
static int upgrade0836(Save *save){
    // Keep only rewards actually earned before the FC14 and FC67 changes.
    for(int e=0;e<NR;e++){
        int old=mode0835(e);
        if(old!=mode0836(e)||old!=races[e].mode)
            save->previousModeRewards[old]=max(save->previousModeRewards[old],save->won[e]);
    }
    save->format=SaveFormat;
    return validSave(save);
}
static int upgrade0835(Save *save){
    /* 0.8.34 already stores FC40's Chase reward separately. Its best
       event grade may still be a Standard Race result from 0.8.33.
       Only FC04 needs a snapshot of the old Turbo reward. */
    save->previousModeRewards[8]=max(save->previousModeRewards[8],save->won[4-1]);
    return upgrade0836(save);
}
static int upgrade0834(Save *save,int from0833){
    for(int e=0;e<NR;e++){
        int old=from0833?mode0833(e):mode0832(e);
        if(old!=mode0836(e)||old!=races[e].mode)
            save->previousModeRewards[old]=max(save->previousModeRewards[old],save->won[e]);
    }
    save->format=SaveFormat;
    return validSave(save);
}
static int upgrade0831(Save *save){
    /* FC63 used Racing Line through 0.8.30. Keep its old award once.
       A replay earns Standard Race at the actual replay grade only. */
    save->previousModeRewards[3]=max(save->previousModeRewards[3],save->won[TempleEvent]);
    return upgrade0834(save,0);
}
static int upgrade0830(Save *save){
    for(int e=0;e<NR;e++)if(swappedCarCard(e)){
        int c=car0829(e);
        save->previousCarRewards[c]=max(save->previousCarRewards[c],save->won[e]);
    }
    return upgrade0831(save);
}
static int upgrade0829(Save *save){
    /* Snapshot the old Turbo and Skills grades before changing the catalogue.
       Do not exchange the two wins, their car rewards or their credits. */
    save->previousModeRewards[8]=max(save->previousModeRewards[8],save->won[GT70Event]);
    save->previousModeRewards[1]=max(save->previousModeRewards[1],save->won[VolcanoEvent]);
    return upgrade0830(save);
}
static int upgradeFC22(Save *save,int priorMode){
    /* FC22 used Chase through 0.8.26 and Duel only in 0.8.27.
       Preserve that grade once. Replays improve Driving Skills alone. */
    save->previousModeRewards[priorMode]=max(save->previousModeRewards[priorMode],save->won[22-1]);
    return upgrade0829(save);
}
static int upgrade0825(Save *save){
    save->format=SaveFormat;
    save->driftGrade=save->legacyCup=0;
    int complete=1;
    for(int e=0;e<NR;e++){
        if(!save->won[e])complete=0;
        if(races[e].mode!=DriftMode)continue;
        int old=mode0824(e);
        save->previousModeRewards[old]=max(save->previousModeRewards[old],save->won[e]);
    }
    /* Grandfather previously completed careers and earned Collection awards. */
    if(complete)for(int e=0;e<NR;e++)if(races[e].mode==DriftMode)
        save->driftGrade=max(save->driftGrade,save->won[e]);
    save->legacyCup=!!(save->noticesShown&CollectionAward)||legacyCredits(save)==(1u<<LegacyModes)-1;
    return upgradeFC22(save,0);
}
static void creditMigratedEvents(Save *save){
    /* Carry credit only where car, direction and mode were all earned.
       Never infer a new unlock from an event number that changed meaning. */
    for(int e=0;e<NR;e++){
        Race r=races[e];
        save->won[e]=min(save->previousCarRewards[car0829(e)],
            min(save->previousLayoutRewards[r.track][r.rev],save->previousModeRewards[e==6-1?0:mode0824(e)]));
    }
}
static int readCareer(HANDLE file,Save *save){
    DWORD size=GetFileSize(file,NULL),n;
    if(size==sizeof *save){
        if(!ReadFile(file,save,size,&n,NULL)||n!=size)return 0;
        if(save->format==Format085){
            /* FC64 granted Racing Line up to 0.8.5. Keep that unlock once,
               without granting it for new Driving Skills wins or improvements. */
            save->format=Format0819;
            save->previousModeRewards[3]=max(save->previousModeRewards[3],save->won[64-1]);
        }
        if(save->format==Format0819){
            /* Preserve the old FC06 Chase grade once. Repeating the event
               in Elimination can only improve the new mode. */
            save->previousModeRewards[0]=max(save->previousModeRewards[0],save->won[6-1]);
            save->format=Format0824;
        }
        if(save->format==Format0824)return upgrade0825(save);
        if(save->format==Format0826)return upgradeFC22(save,0);
        if(save->format==Format0827)return upgradeFC22(save,7);
        if(save->format==Format0828)return upgrade0829(save);
        if(save->format==Format0829)return upgrade0830(save);
        if(save->format==Format0830)return upgrade0831(save);
        if(save->format==Format0832)return upgrade0834(save,0);
        if(save->format==Format0833)return upgrade0834(save,1);
        if(save->format==Format0834)return upgrade0835(save);
        if(save->format==Format0835)return upgrade0836(save);
        if(save->format==Format0836)return upgrade0837(save);
        return validSave(save);
    }
    if(size==sizeof(Save079)){
        if(!import079(file,save))return 0;
        creditMigratedEvents(save);return upgrade0825(save);
    }
    Save078 old={0};
    if(!readLegacy(file,&old))return 0;
    memset(save,0,sizeof *save);save->format=SaveFormat;
    memcpy(save->emblems,old.emblems,sizeof old.emblems);
    memcpy(save->previousModeRewards,old.previousModeRewards,sizeof old.previousModeRewards);
    save->noticesShown=old.noticesShown;
    WORD shields=0xffff;
    for(int e=0;e<76;e++){
        int level=old.won[e],c=legacyEvents[e].car,t=legacyEvents[e].track;
        int d=legacyEvents[e].rev,m=legacyEvents[e].mode;
        if(level>3)return 0;
        if(!level){shields&=(WORD)~(1u<<legacyEvents[e].theme);continue;}
        save->previousCredits+=level;
        save->previousCarRewards[c]=max(save->previousCarRewards[c],level);
        save->previousLayoutRewards[t][d]=max(save->previousLayoutRewards[t][d],level);
        save->previousModeRewards[m]=max(save->previousModeRewards[m],level);
    }
    save->previousShields=old.previousShields|shields;
    for(int i=0;i<4;i++){
        int car=legacyEvents[stockEvents[i].retained].car;
        save->previousCarRewards[car]=max(save->previousCarRewards[car],old.previousStockRewards[i]);
    }
    creditMigratedEvents(save);
    return upgrade0825(save);
}
