/* NTHORDER.C: module entry points, input states, menus, moving and fighting */

#include "gcomm.h"
#include "majorbbs.h"
#include "dos.h"
#include "nthorder.h"
#include "ocdefs.h"
#include "worldvar.h"

char *verstr="VERSION";  /* printable version */
char *versnum="1.00.2";  /* numeric game version */
int terrsiz=sizeof(struct terr);  /* territory record size in bytes */
int playsiz=sizeof(struct player);  /* player record size in bytes */
int villsiz=sizeof(struct village);  /* village record size in bytes */
int allysiz=sizeof(struct alliance);  /* alliance record size in bytes */
int castsiz=sizeof(struct castle);  /* castle record size in bytes */
int armysiz=sizeof(struct army);  /* army record size in bytes */
int critsiz=sizeof(struct critter);  /* creature record size in bytes */
int confsiz=sizeof(struct config);  /* configuration record size in bytes */
int newssz1=sizeof(struct news);  /* first bulletin size */
int newssz2=sizeof(struct news);  /* second bulletin size */
int msgsiz=sizeof(struct msgrec);  /* message record size in bytes */
#include "octables.h"

int upstep=0;  /* update interval */
int upplay=0;  /* player update flag */
int resetnow=0;  /* immediate reset flag */
int resetday=0;                 /* not used */
int unregd=0;  /* unregistered flag */
int upcrit=1;  /* creature update flag */
int upvillr=1;  /* village refresh state */
int villcur=1;                  /* not used */
int castcur=1;                  /* not used */
int playcur=1;                  /* not used */
int villstep=1;  /* village update interval */
int caststep=1;  /* castle update interval */
int playstep=1;  /* player update interval */
int badcmd=1;  /* invalid command flag */
int busy=0;  /* operation in progress */
long atkleft=0;  /* surviving attackers */
long armleft=0;  /* army strength remaining */
int lastbar=999;  /* previous progress bar position */
int barrow=0;                   /* not used */
int barcol=0;                   /* not used */
int lastpct=999;                /* not used */
int atkgone=0;  /* attackers lost */
int defgone=0;  /* defenders lost */
long defleft=0;  /* surviving defenders */
int debugon=0;  /* diagnostics enabled */
int nterrs=500;  /* number of territory records */
int nplays=20;  /* number of player records */
int nvills=200;  /* number of village records */
int nalls=20;  /* number of alliances */
int ncasts=100;  /* number of castle records */
int narmys=100;  /* number of army records */
int ncrits=60;  /* number of creature records */
int nospace=0;  /* insufficient room flag */
int swrdcost=200;  /* sword price */
int bowcost=200;  /* price of a bow */
struct module nthmodule={  /* host callback table */
     "",
     nthlon,
     nthinp,
     nthsts,
     NULL,
     NULL,
     nthhup,
     nthmcu,
     NULL,
     nthfin
};
int newvill=0;                  /* not used */
int newterr=0;  /* new territory number */
int newcast=0;                  /* not used */
int modnum=0;  /* module number */
struct army *army;  /* working army record */
struct player *play;  /* working player record */
struct terr *terr;  /* territory number */
struct castle *cast;  /* working castle record */
struct village *vill;  /* working village record */
struct alliance *ally;  /* working alliance record */
struct critter *crit;  /* creature record */
struct config config;  /* game configuration */
struct news *news1;  /* working news record */
struct news *news2;  /* working news record */
struct msgrec msgrec;  /* private message record */
char titlebuf[64];              /* not used */
int newterrs;  /* new territory record count */
int newplays;  /* new player record count */
int newvills;  /* new village record count */
int newbuilt;  /* new construction count */
int newalls;  /* new alliance count */
int newcasts;  /* new castle record count */
int newarmys;  /* new army record count */
int newcrits;  /* new creature record count */
struct btvblk *confbb;  /* configuration database handle */
struct btvblk *terrbb;  /* territory database handle */
struct btvblk *playbb;  /* player database handle */
struct btvblk *villbb;  /* village database handle */
struct btvblk *allybb;  /* alliance database handle */
struct btvblk *castbb;  /* castle database handle */
struct btvblk *armybb;  /* army database handle */
struct btvblk *critbb;  /* creature database handle */
struct btvblk *newsbb;  /* news database handle */
struct btvblk *msgbb;  /* message database handle */
int nthstt;  /* module state number */
char *scrbuf;  /* screen image buffer */
int ticks;  /* timer count */
int nconfs;  /* number of configuration records */
char owner[90];  /* owner identifier */
char keyin;  /* last input character */
long price;  /* unit price */
char numtmp[6];                 /* not used */
struct user *othptr;  /* other player session */
char numstr[8];  /* formatted number */
char who2[20];  /* second player name */
char who[30];  /* player identification text */
char stance[80];  /* stance text */
char whobuf[29];                /* not used */
char *line;  /* text buffer */
char yesno[5];                  /* not used */
char regkey[60];  /* registration text */
char datebuf[10];               /* not used */
char tmp[300];  /* shared work buffer */
char sysokey[15];               /* not used */
char regno[12];  /* registration number */
char godkey[15];  /* operator access key */
char playkey[15];  /* game access key */
int isorder;  /* Order affiliation flag */
int ischaos;  /* Chaos affiliation flag */
int isneutral;                  /* not used */
long total;  /* running total */
int i;  /* shared loop index */
int j;  /* shared loop index */
int k;  /* shared loop index */
int m;  /* shared loop index */
int exitter;  /* exit territory */
int r;  /* shared loop index */
int q;                          /* not used */
int n;  /* shared loop index */
int regdone;                    /* not used */
int regbad;  /* registration failure flag */
char *confptr;  /* configuration buffer */
int plysort[200];  /* player ranking order */
int allsort[200];  /* alliance ranking order */
char *msgstr;  /* message buffer */
char *terrblk;  /* storage for territory records */
char *villblk;  /* storage for village records */
char *playblk;  /* storage for player records */
char *allyblk;  /* storage for alliance records */
char *castblk;  /* storage for castle records */
char *armyblk;  /* storage for army records */
char *critblk;  /* storage for creature records */
#ifdef GCWINNT
HMCVFILE nthmb;  /* game message catalog */
#else
FILE *nthmb;  /* game message catalog */
#endif
long atklost;  /* attacker losses */
long deflost;  /* defender losses */
struct usracc *othacc;  /* other account record */
char *othname;                  /* not used */
struct vda *othvda;  /* other channel game state */

/* Register the module and open the campaign files. */
#ifdef GCWINNT
void init__nthorder(void)
#else
void INIT__NTHORDER(void)
#endif
{
     resetnow=0;
     sprintf(tmp,"Order & Chaos v:%s","1.00.2");
     shocst(tmp,"%s","");
     stzcpy(nthmodule.descrp,gmdnam("NTHORDER.MDF"),25);
     modnum=register_module(&nthmodule);
     nthstt=modnum;
#ifdef GCWINNT
     dclvda(sizeof(struct vda));
#else
     dclvda(793);
#endif
     nthmb=opnmsg("NTHORDER.MCV");
     strcpy(regno,bturno);
     msgstr=msgscan("NTHORDER.MSG","REGCODE");
     strcpy(regkey,msgstr);
     msgstr=msgscan("NTHORDER.MSG","GODKEY");
     strcpy(godkey,msgstr);
     msgstr=msgscan("NTHORDER.MSG","PLAYKEY");
     strcpy(playkey,msgstr);
     initconf();
     alcrecs();
     scrlup();
     cntyaks();
     if (notok) {
          shocst("Files Missing/Damaged","%s","");
     }
     newgame();
     chkreg2();
     opndata();
     loaddata();
     sortall();
     swrdcost=(config.day%30)+150;
     bowcost=175-(config.day%30);
     scrldn();
     rtkick(20,crittick);
     rtkick(1200,hrvills);
}

/* Load the campaign settings and record counts. */
void initconf(void)
{
     FILE *fp;  /* open stream */

     fp=fopen("nthorder.cfg","rb");
     config.rotrate=10;
     config.day=1;
     config.refill=4;
     config.moonday=0;
     config.season=0;
     config.handles=1;
     config.crdrate=60;
     config.daymoves=1200;
     config.ordgold=0L;
     config.chagold=0L;
     config.ordtroops=0L;
     config.order=0;
     config.chaos=0;
     config.econ=0;
     config.peasants=240000L;
     config.ntrail=12;
     config.chaos=0;
     config.order=0;
     config.ordtroops=0L;
     config.chagold=0L;
     config.ordgold=0L;
     config.castles=0;
     config.villages=0;
     if (fp) {
          fread(&config,confsiz,1,fp);
          nterrs=config.nterrs;
          nplays=config.nplays;
          nvills=config.nvills;
          nalls=config.nalls;
          narmys=config.narmys;
          ncrits=config.ncrits;
          ncasts=config.ncasts;
     }
     if (config.maxdeath < 1) {
          config.maxdeath=4;
     }
     fclose(fp);
}

/* Clean up the session after a lost connection. */
void nthhup(void)
{
     if (isuidc(usaptr->userid[0]) && usrptr->state == nthstt) {
          usaptr->scnbrk=vdaptr->syssbk;
          if (vdaptr->player) {
               usaptr->ansifl=vdaptr->ansifl;
               usaptr->scnbrk=vdaptr->scnbrk;
               vdaptr->player->online=-1;
               updarmy(vdaptr->army->id);
               updplay(vdaptr->player->id);
          }
     }
}

/* Restore the previous menu prompt. */
void oldprompt(void)
{
     setmbk(nthmb);
     prompt();
     rstmbk();
}

/* Dispatch input according to the current menu and pending action. */
int nthinp(void)
{

     busy=1;
     if (debugon) {
          prf("(SubState:%d)",usrptr->substt);
          outprf(usrnum);
     }
     if (regbad) {
          unregd=1;
     }
     setmbk(nthmb);
     do {
          if (usrptr->substt == 300 || usrptr->substt == 400 || usrptr->substt == 500 || usrptr->substt == 600) {
               if (vdaptr->player->moves < 0) {
                    vdaptr->player->moves=0;
               }
               if (vdaptr->player->gold < 0L) {
                    vdaptr->player->gold=0L;
               }
          }
          bgncnc();
          switch (usrptr->substt) {
          long amt;  /* transaction amount */
          char upname[40];  /* uppercase name */

          case 0:
               eatline();
               vdaptr->echo=0;
               if (usaptr->flags&ONEMIN) {
                    vdaptr->echo=1;
               }
               usaptr->flags|=ONEMIN;
               if (notok) {
                    prfmsg(YIKES);
                    return(0);
               }
               if (!gen_haskey(playkey,usrnum,usrptr)) {
                    prfmsg(NOKEY);
                    return(0);
               }
               vdaptr->syssbk=usaptr->scnbrk;
               usaptr->scnbrk=2;
               vdaptr->scnbrk=usaptr->scnbrk;
               vdaptr->config=&config;
               vdaptr->more=0;
               if (config.chagold < config.ordgold) {
                    prfmsg(HYPE2);
               }
               else {
                    prfmsg(HYPE);
               }
               outprf(usrnum);
               strcpy(vdaptr->prompt,"Command");
               usrptr->substt=INF1;
               if (margc == 1) {
                    if (toupper(margv[0] == 'X')) {
                         usaptr->scnbrk=vdaptr->syssbk;
                         if (vdaptr->player) {
                              vdaptr->player->online=-1;
                              updarmy(vdaptr->army->id);
                              updplay(vdaptr->player->id);
                         }
                         rstmbk();
                         return(0);
                    }
               }
               vdaptr->player=0L;
               break;
          case 199:
               eatline();
               prf("\33[2J");
               if (config.chagold < config.ordgold) {
                    prfmsg(HYPE2);
               }
               else {
                    prfmsg(HYPE);
               }
               outprf(usrnum);
               usrptr->substt=INF1;
               break;
          case 200:
               vdaptr->key=cncchr();
               eatline();
               if (vdaptr->key == 'X') {
                    usaptr->scnbrk=vdaptr->syssbk;
                    if (vdaptr->player) {
                         usaptr->ansifl=vdaptr->ansifl;
                         vdaptr->player->online=-1;
                         updarmy(vdaptr->army->id);
                         updplay(vdaptr->player->id);
                         readnone();
                    }
                    rstmbk();
                    usaptr->scnbrk=vdaptr->scnbrk;
                    if (!vdaptr->echo) {
                         usaptr->flags=usaptr->flags-ONEMIN;
                         return(0);
                    }
                    return(0);
               }
               if (vdaptr->key == 'I') {
                    prfmsg(INSTBAK);
                    outprf(usrnum);
                    vdaptr->retst=200;
                    usrptr->substt=INF3;
               }
               else {
                    if (vdaptr->key == 'H') {
                         begscore();
                         prfmsg(HITOP);
                         outprf(usrnum);
                         break;
                    }
                    if (vdaptr->key == 'P') {
                         usaptr->scnbrk=2;
                         vdaptr->nextst=899;
                         prf("\33[0;34;40m\33[2J\n");
                         pause();
                         eatline();
                         btuinj(usrnum,240);
                         outprf(usrnum);
                         vdaptr->newsno=config.newscnt;
                         usrptr->substt=903;
                         break;
                    }
                    prf("\33[2J");
                    prfmsg(HYPE);
                    outprf(usrnum);
               }
               break;
          case 201:
               vdaptr->player->alignlv=getalin(vdaptr->player->align);
               vdaptr->player->rank=getrank(vdaptr->player->exper);
               strcpy(vdaptr->prompt,"Command");
               if (vdaptr->player->terr < 1 || vdaptr->player->terr > nterrs) {
                    vdaptr->player->terr=1;
               }
               markseen(vdaptr->player->terr);
               vdaptr->player->moves-=(vdaptr->army->carts/12)+1;
               vdaptr->terr=ptrblok(terrblk,vdaptr->player->terr);
               vdaptr->army->terr=vdaptr->player->terr;
               if (vdaptr->terr->village) {
                    vdaptr->village=ptrblok(villblk,vdaptr->terr->village);
               }
               if (vdaptr->terr->castle) {
                    vdaptr->castle=ptrblok(castblk,vdaptr->terr->castle);
               }
               if (vdaptr->terr->village > 0 && vdaptr->village->guest == vdaptr->player->id) {
                    prfmsg(YAWN1,vdaptr->village->name);
                    vdaptr->player->castle=-1;
                    vdaptr->village->guest=0;
                    updvill(vdaptr->village->id);
                    updplay(vdaptr->player->id);
               }
               moveto(vdaptr->player->terr);
               if (vdaptr->player->castle > 0) {
                    strcpy(vdaptr->prompt,"Castle");
                    usrptr->substt=600;
               }
               else {
                    debug("moved",vdaptr->player->terr);
                    updarmy(vdaptr->army->id);
                    updplay(vdaptr->player->id);
                    vdaptr->player->castle=-1;
                    shoinfo();
                    eatline();
                    usrptr->substt=703;
                    vdaptr->nextst=300;
                    vdaptr->page=0;
                    vdaptr->amount=1L;
                    memset(&msgrec,0,msgsiz);
                    strcpy(&msgrec,"0");
                    if (readmsg()) {
                         btuinj(usrnum,240);
                         break;
                    }
                    usrptr->substt=300;
                    prompt();
               }
               break;
          case 202:
               keyin=toupper(cncchr());
               switch (keyin) {
               case 'A':
                    prfmsg(INSTBAK);
                    break;
               case 'B':
                    prfmsg(INST1);
                    break;
               case 'C':
                    prfmsg(INST2);
                    break;
               case 'D':
                    prfmsg(INST3);
                    break;
               case 'E':
                    prfmsg(INST4);
                    break;
               case 'F':
                    prfmsg(INST5);
                    break;
               case 'G':
                    prfmsg(INST6);
                    break;
               case 'H':
                    prfmsg(INST7);
                    break;
               default:
                    usrptr->substt=vdaptr->retst;
                    if (vdaptr->retst == 200) {
                         if (config.chagold < config.ordgold) {
                              prfmsg(HYPE2);
                         }
                         else {
                              prfmsg(HYPE);
                         }
                    }
                    else {
                         prompt();
                    }
                    break;
               }
               outprf(usrnum);
               break;
          case 300:
               vdaptr->player->castle=-1;
               vdaptr->army->player=vdaptr->player->id;
               vdaptr->travel=0;
               vdaptr->word=cncwrd();
               keyin=toupper(margv[0][0]);
               mainmenu(keyin);
               break;
          case 301:
               vdaptr->amount=atol(input);
               vdaptr->word=cncnum();
               if (vdaptr->player->terr < 11 || vdaptr->player->terr == (nterrs/2) || vdaptr->player->terr > (nterrs-11)) {
                    prfmsg(NODEPL);
                    usrptr->substt=300;
                    prompt();
               }
               else {
                    strcpy(vdaptr->buf,vdaptr->word);
                    i=atol(vdaptr->buf);
                    if (vdaptr->amount < 1L) {
                         vdaptr->terr->troops=0L;
                         vdaptr->terr->owner=0;
                         prf("\n No soldiers deployed.\n");
                         updterr(vdaptr->terr->id);
                         prompt();
                         usrptr->substt=300;
                         break;
                    }
                    if (vdaptr->amount <= vdaptr->army->troops) {
                         vdaptr->terr->troops=vdaptr->amount;
                         vdaptr->terr->owner=vdaptr->player->id;
                         vdaptr->army->troops-=vdaptr->amount;
                         updarmy(vdaptr->army->id);
                         usrptr->substt=302;
                         prfmsg(STYLE1);
                         outprf(usrnum);
                         break;
                    }
                    prfmsg(LOCHAMP);
                    prompt();
                    usrptr->substt=300;
               }
               break;
          case 302:
               keyin=toupper(cncchr());
               if (keyin == 'D') {
                    vdaptr->terr->stance=1;
                    updterr(vdaptr->terr->id);
               }
               else if (keyin == 'O') {
                    vdaptr->terr->stance=4;
                    updterr(vdaptr->terr->id);
               }
               else if (keyin == 'T') {
                    vdaptr->terr->stance=0;
                    updterr(vdaptr->terr->id);
               }
               else {
                    prfmsg(STYLE1);
                    outprf(usrnum);
                    break;
               }
               if (vdaptr->player->alliance > 0) {
                    prfmsg(STYLE2);
                    outprf(usrnum);
                    usrptr->substt=397;
               }
               else {
                    prompt();
                    usrptr->substt=300;
               }
               break;
          case 303:
               strcpy(tmp,input);
               tmp[30]=0;
               strcpy(vdaptr->castle->name,tmp);
               if (vdaptr->castle->name[0] == 0) {
                    prfmsg(NEEDTXT);
                    outprf(usrnum);
                    break;
               }
               addexper(50L);
               if (vdaptr->player->align < 0L) {
                    addalign(-25L);
               }
               else {
                    addalign(25L);
               }
               sprintf(tmp,"\33[0;36mCastle %s began construction.",vdaptr->castle->name);
               addnews(tmp);
               updplay(vdaptr->find);
               prfmsg(CASTART);
               eatline();
               prompt();
               updcast(vdaptr->castle->id);
               config.castles++;
               usrptr->substt=300;
               break;
          case 304:
               strcpy(tmp,input);
               tmp[30]=0;
               strcpy(vdaptr->village->name,tmp);
               if (vdaptr->village->name[0] == 0) {
                    prfmsg(NEEDTXT);
                    outprf(usrnum);
                    break;
               }
               eatline();
               addexper(50L);
               if (vdaptr->player->align < 0L) {
                    addalign(-25L);
               }
               else {
                    addalign(25L);
               }
               updplay(vdaptr->find);
               sprintf(tmp,"Village %s has begun construction",vdaptr->village->name);
               addnews(tmp);
               updterr(vdaptr->terr->id);
               updplay(vdaptr->player->id);
               updvill(vdaptr->village->id);
               prfmsg(VLSTRT,vdaptr->village->building);
               prompt();
               usrptr->substt=300;
               break;
          case 305:
               keyin=cncchr();
               usrptr->substt=304;
               bldvill();
               break;
          case 306:
               vdaptr->word=cncwrd();
               strcpy(vdaptr->buf,input);
               usrptr->substt=300;
               saypub();
               eatline();
               break;
          case 307:
               vdaptr->word=cncwrd();
               strcpy(vdaptr->buf,input);
               saychan();
               eatline();
               usrptr->substt=300;
               break;
          case 308:
               break;
          case 309:
#ifdef GCWINNT
               vdaptr->word=(char *)(long)toupper(cncchr());
               if (vdaptr->word == (char *)89L) {
#else
               vdaptr->word=toupper(cncchr());
               if (vdaptr->word == 89L) {
#endif
                    bignum(vdaptr->army->troops);
                    prfmsg(TROPQ1,who);
                    outprf(usrnum);
                    usrptr->substt=310;
               }
               else {
                    usrptr->substt=399;
                    btuinj(usrnum,240);
                    if (vdaptr->sel < nplays) {
                         vdaptr->sel++;
                         break;
                    }
                    if (vdaptr->retst < ncrits) {
                         vdaptr->retst++;
                         break;
                    }
                    vdaptr->line++;
               }
               break;
          case 310:
               vdaptr->empties=cncint();
               eatline();
               if (vdaptr->empties > 30000) {
                    prfmsg(ONLY30);
                    prompt();
                    usrptr->substt=300;
               }
               else if (badrange(vdaptr->empties,1,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=300;
                    prompt();
               }
               else if (vdaptr->empties > vdaptr->army->troops) {
                    prfmsg(TROP2);
                    prompt();
                    usrptr->substt=300;
               }
               else {
                    if (!vdaptr->retst) {
                         atkplay();
                    }
                    else if (!vdaptr->line) {
                         atkcrit();
                    }
                    else {
                         atkarmy();
                    }
                    if (!ckdead(vdaptr->player,0L)) {
                         usrptr->substt=300;
                         prompt();
                    }
               }
               break;
          case 311:
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'T' && vdaptr->terr->stance) {
                    prfmsg(HI5);
                    outprf(usrnum);
               }
               else {
                    switch (keyin) {
                         case 65:
                         sprintf(tmp,"\n\33[0;5;31m%s is attacking your troops in %s (%d)!\33[0;1;37m\n",vdaptr->player->name,vdaptr->terr->name,vdaptr->terr->id);
                         telowner(vdaptr->terr->owner,tmp);
                         fight(vdaptr->army->troops,vdaptr->terr->troops);
                         if (vdaptr->terr->troops > 100L) {
                              vdaptr->amount=(vdaptr->terr->troops-defleft);
                              addexper((vdaptr->amount/100L));
                              i=vdaptr->terr->owner;
                              if (i > 1000) {
                                   i-=1000;
                                   ally=ptrblok(allyblk,i);
                                   vdaptr->cost=-(ally->align/4L);
                              }
                              else {
                                   play=ptrblok(playblk,vdaptr->terr->owner);
                                   vdaptr->cost=-(play->align/4L);
                              }
                              addalign(vdaptr->cost);
                         }
                         vdaptr->army->troops=atkleft;
                         vdaptr->terr->troops=defleft;
                         sprintf(tmp,"\33[0;31m %s battled at %s.",vdaptr->player->name,vdaptr->terr->name);
                         addnews(tmp);
                         if (!vdaptr->terr->troops) {
                              vdaptr->terr->owner=0;
                              prfmsg(GLOAT1);
                              usrptr->substt=300;
                              updterr(vdaptr->terr->id);
                              updplay(vdaptr->player->id);
                              updarmy(vdaptr->army->id);
                              prompt();
                         }
                         else {
                              bignum(atkleft);
                              strcpy(tmp,who);
                              bignum(defleft);
                              prfmsg(HI4,tmp,who);
                              updplay(vdaptr->player->id);
                              updarmy(vdaptr->army->id);
                              sprintf(tmp,"\n\33[0;31m%s has reduced your troops in %s (%d) to %s soldiers!\33[0;1;37m\n",vdaptr->player->name,vdaptr->terr->name,vdaptr->terr->id,who);
                              telowner(vdaptr->terr->owner,tmp);
                         }
                         break;
                         case 82:
                         i=vdaptr->player->terr;
                         vdaptr->player->terr=vdaptr->player->prevterr;
                         vdaptr->player->prevterr=i;
                         sprintf(tmp,"\n\33[0;31m%s has retreated from %s (%d)!\33[0;1;37m\n",vdaptr->player->name,vdaptr->terr->name,vdaptr->terr->id);
                         telowner(vdaptr->terr->owner,tmp);
                         moveto(vdaptr->player->terr);
                         begdesc();
                         updplay(vdaptr->player->id);
                         usrptr->substt=300;
                         break;
                         case 84:
                         price=(10L*vdaptr->terr->troops);
                         if (vdaptr->player->gold < price) {
                              bignum(price);
                              prfmsg(HI7,who);
                              outprf(usrnum);
                              break;
                         }
                         i=vdaptr->terr->owner;
                         if (i > 1000) {
                              i-=1000;
                         }
                         else {
                              play=ptrblok(playblk,i);
                              play->gold+=price;
                         }
                         vdaptr->player->gold-=price;
                         bignum(price);
                         sprintf(tmp,"\n\33[0;31m%s has paid %s toll in %s (%d)!\33[0;1;37m\n",vdaptr->player->name,who,vdaptr->terr->name,vdaptr->terr->id);
                         telowner(vdaptr->terr->owner,tmp);
                         updplay(vdaptr->player->id);
                         usrptr->substt=300;
                         prompt();
                         break;
                         default:
                         prfmsg(HI6);
                         if (vdaptr->terr->stance) {
                              prfmsg(HI2);
                         }
                         else {
                              prfmsg(HI1);
                         }
                         outprf(usrnum);
                         break;
                    }
               }
               break;
          case 312:
               prfmsg(HI3);
               outprf(usrnum);
               fight(vdaptr->army->troops,vdaptr->terr->troops);
               if (vdaptr->terr->troops > 1000L && atkleft > 0L) {
                    vdaptr->amount=(vdaptr->terr->troops-defleft);
                    addexper((vdaptr->amount/1000L));
                    i=vdaptr->terr->owner;
                    if (i > 1000) {
                         i-=1000;
                         ally=ptrblok(allyblk,i);
                         vdaptr->cost=-(ally->align/4L);
                    }
                    else {
                         play=ptrblok(playblk,vdaptr->terr->owner);
                         vdaptr->cost=-(play->align/4L);
                    }
                    addalign(vdaptr->cost);
               }
               vdaptr->army->troops=atkleft;
               vdaptr->terr->troops=defleft;
               ckdead(vdaptr->player,0L);
               prompt();
               break;
          case 313:
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'A') {
                    sprintf(tmp,"\n\33[0;31m%s is attacking castle %s!\n",vdaptr->player->name,vdaptr->castle->name);
                    telowner(vdaptr->castle->owner,tmp);
                    price=vdaptr->castle->plating;
                    fight(vdaptr->army->troops,price);
                    if (vdaptr->castle->plating > 1000L) {
                         vdaptr->amount=(vdaptr->castle->plating-defleft);
                         addexper((vdaptr->amount/1000L));
                         i=vdaptr->terr->owner;
                         if (i > 1000) {
                              i-=1000;
                              ally=ptrblok(allyblk,i);
                              vdaptr->cost=-(ally->align/4L);
                         }
                         else {
                              play=ptrblok(playblk,vdaptr->terr->owner);
                              vdaptr->cost=-(play->align/4L);
                         }
                         addalign(vdaptr->cost);
                    }
                    vdaptr->army->troops=atkleft;
                    vdaptr->castle->plating-=price;
                    vdaptr->castle->plating+=defleft;
                    bignum(vdaptr->army->troops);
                    updarmy(vdaptr->army->id);
                    updcast(vdaptr->castle->id);
                    updarmy(vdaptr->army->id);
                    prf("%s soldiers remain in Army %s .",who,vdaptr->army->name);
                    if (vdaptr->castle->plating < 1L) {
                         chgcast();
                    }
               }
               else {
                    usrptr->substt=300;
                    sprintf(tmp,"\n\33[0;31m%s retreated from castle %s!\n",vdaptr->player->name,vdaptr->castle->name);
                    telowner(vdaptr->castle->owner,tmp);
                    prf("\nYour army retreats from the castle perimeter.\n");
                    prompt();
               }
               break;
          case 314:
               keyin=cncchr();
               vdaptr->sel=1;
               eatline();
               if (!vdaptr->sel) {
                    break;
               }
               else {
                    vdaptr->sel=1;
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               break;
          case 322:
               keyin=cncchr();
               eatline();
               vdaptr->sel=1;
               usrptr->substt=300;
               prompt();
               break;
          case 315:
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'A') {
                    price=vdaptr->castle->troops;
                    if (price > 0L) {
                         sprintf(tmp,"\n\33[0;31m%s is attacking castle %s!\n",vdaptr->player->name,vdaptr->castle->name);
                         telowner(vdaptr->castle->owner,tmp);
                         fight(vdaptr->army->troops,price);
                         if (vdaptr->castle->troops > 100L && atkleft > 0L) {
                              vdaptr->amount=(vdaptr->castle->troops-defleft);
                              addexper((vdaptr->amount/100L));
                              i=vdaptr->castle->owner;
                              if (i > 1000) {
                                   i-=1000;
                                   ally=ptrblok(allyblk,i);
                                   vdaptr->cost=-(ally->align/4L);
                              }
                              else {
                                   play=ptrblok(playblk,vdaptr->terr->owner);
                                   vdaptr->cost=-(play->align/4L);
                              }
                              addalign(vdaptr->cost);
                         }
                         vdaptr->army->troops=atkleft;
                         vdaptr->castle->troops-=price;
                         vdaptr->castle->troops+=defleft;
                         bignum(vdaptr->army->troops);
                         prf("%s soldiers remain in Army %s .\n",who,vdaptr->army->name);
                         bignum(vdaptr->castle->troops);
                         prfmsg(CASGAT2,who);
                         prfmsg(HI2);
                         updcast(vdaptr->castle->id);
                         updarmy(vdaptr->army->id);
                         outprf(usrnum);
                    }
                    if (vdaptr->castle->troops < 1L) {
                         sprintf(tmp,"\n\33[0;31m%s has stormed castle %s!\n",vdaptr->player->name,vdaptr->castle->name);
                         telowner(vdaptr->castle->owner,tmp);
                         strcpy(vdaptr->prompt,"Castle");
                         usrptr->substt=600;
                         prfmsg(CASGAT3,vdaptr->castle->name);
                         updplay(vdaptr->find);
                         outprf(usrnum);
                         sprintf(tmp,"\33[0;31m %s stormed castle %s.",vdaptr->player->name,vdaptr->castle->name);
                         addnews(tmp);
                    }
                    else {
                         bignum(vdaptr->castle->troops);
                         prfmsg(CASGAT,who);
                         outprf(usrnum);
                    }
               }
               else {
                    sprintf(tmp,"%s returns from castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
                    telterr(vdaptr->player->terr,tmp);
                    vdaptr->player->castle=-1;
                    usrptr->substt=300;
                    sprintf(tmp,"\n\33[0;31m%s is retreating from castle %s!\n",vdaptr->player->name,vdaptr->castle->name);
                    telowner(vdaptr->castle->owner,tmp);
                    if (random(100) == 4) {
                         prfmsg(CASRET1,vdaptr->castle->name);
                    }
                    else {
                         prfmsg(CASRETR,vdaptr->castle->name);
                    }
                    prompt();
               }
               break;
          case 316:
               vdaptr->sel=cncint();
               if (badrange(vdaptr->empties,1,narmys)) {
                    prf("%s",tmp);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               eatline();
               if (vdaptr->sel > 0 && vdaptr->sel < narmys) {
                    army=ptrblok(armyblk,vdaptr->sel);
                    if (isowner(army->owner)) {
                         vdaptr->player->terr=army->terr;
                         vdaptr->player->army=vdaptr->sel;
                         vdaptr->army->player=-1;
                         vdaptr->army=ptrblok(armyblk,vdaptr->sel);
                         vdaptr->army->player=vdaptr->player->id;
                         moveto(vdaptr->player->terr);
                         updarmy(vdaptr->army->id);
                         updplay(vdaptr->player->id);
                    }
                    else {
                         prfmsg(DODO1);
                    }
               }
               usrptr->substt=300;
               prompt();
               break;
          case 317:
               keyin=cncchr();
               prfmsg(CONTJOUR);
               usrptr->substt=319;
               outprf(usrnum);
               break;
          case 318:
               keyin=toupper(cncchr());
               if (keyin == 'S') {
                    vdaptr->travel=1;
               }
               else if (keyin == 'R') {
                    vdaptr->travel=2;
               }
               else {
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               vdaptr->lstmax=8;
               vdaptr->listing=104;
               vdaptr->homeloc=vdaptr->player->terr;
               for (newterr=0 ; newterr < 10 ; newterr++) {
                    vdaptr->trail[newterr]=0;
               }
               for (newterr=0 ; newterr < 8 ; newterr++) {
                    vdaptr->trail[newterr+1]=vdaptr->terr->exits[newterr];
                    markseen(vdaptr->trail[newterr]);
               }
               vdaptr->lstcnt=0;
               usrptr->substt=317;
               btuinj(usrnum,240);
               break;
          case 319:
               keyin=toupper(cncchr());
               if (keyin != 'Y') {
                    usrptr->substt=300;
                    prompt();
               }
               else {
                    vdaptr->j++;
                    if (vdaptr->j < (vdaptr->depth+1)) {
                         moveto(vdaptr->path2[vdaptr->j]);
                         usrptr->substt=317;
                         btuinj(usrnum,240);
                         break;
                    }
                    usrptr->substt=317;
                    btuinj(usrnum,240);
               }
               break;
          case 320:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    terr=ptrblok(terrblk,vdaptr->i);
                    if (!isowner(terr->owner) || !terr->troops) {
                         prfmsg(GIFDANG);
                         outprf(usrnum);
                         usrptr->substt=321;
                         break;
                    }
                    else {
                         sprintf(tmp,"\33[1;37m Army %s rises into the air and vanishes.",vdaptr->army->name);
                         telterr(vdaptr->player->terr,tmp);
                         sprintf(tmp,"\33[1;37m You hear the sounds of massive wings in the air.");
                         telterr(vdaptr->i,tmp);
                         griffin();
                         break;
                    }
                    break;
               }
               else {
                    begpath();
                    break;
               }
               break;
          case 321:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    sprintf(tmp,"\33[1;37m Army %s rises into the air and vanishes.",vdaptr->army->name);
                    telterr(vdaptr->player->terr,tmp);
                    sprintf(tmp,"\33[1;37m You hear the sounds of massive wings in the air.");
                    telterr(vdaptr->i,tmp);
                    griffin();
               }
               else {
                    usrptr->substt=300;
                    prompt();
               }
               break;
          case 397:
               i=vdaptr->player->id;
               keyin=toupper(cncchr());
               if (keyin == 'A') {
                    i=vdaptr->player->alliance+1000;
               }
               vdaptr->terr->owner=i;
               usrptr->substt=300;
               updterr(vdaptr->terr->id);
               prompt();
               break;
          case 398:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    for (i=0 ; i < 5 ; i++) {
                         vdaptr->army->load[i]=0;
                    }
                    prfmsg(LITTER);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               usrptr->substt=300;
               prompt();
               break;
          case 399:
               usrptr->substt=300;
               prompt();
               break;
          case 400:
               vdaptr->word=cncwrd();
               keyin=toupper(margv[0][0]);
               allymenu(keyin);
               break;
          case 401:
               keyin=toupper(cncchr());
               if (keyin == 'Y' && vdaptr->player->alliance > 0) {
                    ally=ptrblok(allyblk,vdaptr->player->alliance);
                    ally->members--;
                    vdaptr->player->alliance=0;
                    prfmsg(QUITALI,ally->name);
                    sprintf(tmp,"%s has left alliance %s.",vdaptr->player->name,ally->name);
                    addnews(tmp);
                    if (ally->members < 1) {
                         prfmsg(ALLDED,ally->name);
                         ally->name[0]=0;
                    }
                    updally(ally->id);
                    updplay(vdaptr->player->id);
               }
               prompt();
               usrptr->substt=400;
               break;
          case 402:
               i=cncint();
               if (badrange(i,1,nalls)) {
                    prf("%s",tmp);
                    usrptr->substt=400;
                    prompt();
               }
               else {
                    eatline();
                    if (i > 0) {
                         vdaptr->sel=i;
                         ally=ptrblok(allyblk,i);
                         if (ally->name[0] != 0) {
                              if (ally->members > (config.maxall-1)) {
                                   prfmsg(ALLFULL,ally->name);
                                   usrptr->substt=400;
                                   prompt();
                                   break;
                              }
                              prf("\nEnter Password for %s: ",ally->name);
                              outprf(usrnum);
                              ally->members++;
                              updally(ally->id);
                              usrptr->substt=405;
                         }
                         else {
                              prf("That is not a valid Alliance.");
                              usrptr->substt=400;
                              prompt();
                         }
                         break;
                    }
                    prfmsg(ALIQUE);
                    usrptr->substt=400;
                    prompt();
               }
               break;
          case 403:
               input[29]=0;
               strcpy(vdaptr->word,input);
               strcpy(tmp,input);
               tmp[29]=0;
               strcpy(tmp,vdaptr->word);
               for (i=0 ; i < 30 ; i++) {
                    tmp[i]=toupper(tmp[i]);
               }
               keyin=toupper(margv[0][0]);
               if (input[0] == 0) {
                    usrptr->substt=400;
                    prf("\nCancelled.\n");
                    prompt();
                    break;
               }
               else {
                    i=1;
                    i=1;
                    k=0;
                    ally=ptrblok(allyblk,1);
                    while (!(i >= nalls) && ally->name[0] != 0) {
                         if (ally->name[0] != 0) {
                              for (j=0 ; j < 30 ; j++) {
                                   upname[j]=toupper(ally->name[j]);
                              }
                              if (!strcmp(tmp,upname)) {
                                   usrptr->substt=400;
                                   prfmsg(ALISAM);
                                   k=1;
                                   i=nalls+5;
                                   prompt();
                                   break;
                              }
                         }
                         i++;
                         if (ally->name[0] != 0 && (nalls+1) > i) {
                              ally=ptrblok(allyblk,i);
                         }
                    }
                    if (k == 1) {
                         break;
                    }
                    if ((nalls-1) < i) {
                         prfmsg(ALIFUL);
                         usrptr->substt=400;
                         prompt();
                         break;
                    }
                    ally=ptrblok(allyblk,i);
                    strcpy(tmp,input);
                    tmp[30]=0;
                    strcpy(ally->name,tmp);
                    ally->name[0]=toupper(ally->name[0]);
                    vdaptr->player->alliance=i;
                    ally->exper=1L;
                    ally->members=1;
                    prfmsg(ALIMAD);
                    updally(ally->id);
                    sprintf(tmp,"\33[0;36m%s created an alliance called %s.",vdaptr->player->name,ally->name);
                    addnews(tmp);
               }
               usrptr->substt=400;
               prompt();
               break;
          case 404:
               vdaptr->word=cncwrd();
               keyin=toupper(margv[0][0]);
               ally=ptrblok(allyblk,vdaptr->player->alliance);
               strcpy(tmp,input);
               tmp[30]=0;
               strcpy(ally->passwd,tmp);
               for (i=0 ; i < 30 ; i++) {
                    ally->passwd[i]=toupper(ally->passwd[i]);
               }
               prfmsg(PWDSAVD);
               usrptr->substt=400;
               prompt();
               break;
          case 405:
               vdaptr->word=cncwrd();
               strcpy(tmp,input);
               for (i=0 ; i < 30 ; i++) {
                    tmp[i]=toupper(tmp[i]);
               }
               ally=ptrblok(allyblk,vdaptr->sel);
               if (!strcmp(tmp,ally->name)) {
                    prfmsg(ALIHI);
                    play->alliance=vdaptr->sel;
                    updplay(vdaptr->find);
                    vdaptr->alliance=ptrblok(allyblk,vdaptr->sel);
                    sprintf(tmp,"\n\33[1;36m%s has joined your alliance.\n",vdaptr->player->name);
                    telowner(vdaptr->sel+1000,tmp);
                    sprintf(tmp,"%s has joined alliance %s.",vdaptr->player->name,ally->name);
                    addnews(tmp);
                    telowner(vdaptr->sel+1000,tmp);
                    usrptr->substt=400;
                    prompt();
                    break;
               }
               else {
                    prfmsg(ALINOPE);
                    sprintf(tmp,"%s attempted to break into alliance %s.",vdaptr->player->name,ally->name);
                    if (vdaptr->player->exper > 0L) {
                         vdaptr->player->exper-=1L;
                    }
                    if (vdaptr->player->align > 0L) {
                         vdaptr->player->align-=1L;
                    }
                    else {
                         vdaptr->player->align+=1L;
                    }
                    addnews(tmp);
                    telowner(vdaptr->sel+1000,tmp);
                    usrptr->substt=400;
                    prompt();
                    break;
               }
          case 406:
               eatline();
               usrptr->substt=400;
               prompt();
               break;
          case 407:
               eatline();
               usrptr->substt=400;
               prompt();
               break;
          case 408:
               memset(vdaptr->text,0,80);
               strcpy(vdaptr->text,input);
               eatline();
               vdaptr->text[78]=0;
               if (vdaptr->text[1] == 0) {
                    usrptr->substt=400;
                    prompt();
               }
               else {
                    int step;  /* progress increment */

                    for (step=0 ; vdaptr->path2[step] && step < 25 ; step++) {
                         play=ptrblok(playblk,vdaptr->path2[step]);
                         sendmsg(play->name,vdaptr->player->name,vdaptr->text);
                    }
                    for (i=0 ; i < 5 ; i++) {
                         vdaptr->buf[i]=10;
                    }
               }
               break;
          case 499:
               usrptr->substt=400;
               prf("Cancelled.");
               prompt();
               break;
          case 500:
               vdaptr->word=cncwrd();
               keyin=toupper(margv[0][0]);
               villmenu(keyin);
               break;
          case 501:
               break;
          case 502:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    bignum(vdaptr->army->troops);
                    strcpy(tmp,who);
                    bignum(vdaptr->village->guards);
                    usrptr->substt=503;
                    if (vdaptr->village->id < 4) {
                         strcpy(who,"an infinite number of");
                    }
                    prfmsg(VILWAR,vdaptr->village->name,vdaptr->village->name,who,tmp);
                    outprf(usrnum);
               }
               else {
                    usrptr->substt=500;
                    prompt();
               }
               break;
          case 503:
               i=cncint();
               if (!i) {
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               if (badrange(i,1,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               eatline();
               if (vdaptr->village->id < 4) {
                    amt=(vdaptr->army->troops/10L);
                    strcpy(vdaptr->prompt,"Command");
                    usrptr->substt=300;
                    bignum(amt);
                    prfmsg(WAMMO,who);
                    addexper(-500L);
                    vdaptr->army->troops-=vdaptr->army->troops/10L;
                    prompt();
                    break;
               }
               if (i < 0) {
                    i*=-1;
               }
               vdaptr->amount=0L;
               bignum(vdaptr->village->guards);
               vill=vdaptr->village;
               prfmsg(VILATT,vdaptr->village->name);
               vdaptr->army->troops-=(long)i;
               fight((long)i,vdaptr->village->guards);
               vdaptr->amount=(vdaptr->village->guards-defleft);
               addexper((vdaptr->amount/1000L));
               addalign((vdaptr->terr->side == 2 ? (vdaptr->amount/1000L) : (-1L*(vdaptr->amount/1000L))));
               usrptr->substt=300;
               vdaptr->army->troops+=atkleft;
               vdaptr->village->guards=defleft;
               sprintf(tmp,"\33[0;31m %s battled village %s.",vdaptr->player->name,vdaptr->village->name);
               addnews(tmp);
               if (defleft < 1L) {
                    sprintf(tmp,"\33[0;31m %s destroyed village %s.",vdaptr->player->name,vdaptr->village->name);
                    addnews(tmp);
                    vdaptr->village->name[0]=0;
                    vdaptr->village->terr=0;
                    bignum(vdaptr->village->gold);
                    vdaptr->player->gold+=vdaptr->village->gold;
                    vdaptr->village=0L;
                    vdaptr->terr->village=0;
                    vdaptr->terr->bodies+=atklost;
                    vdaptr->terr->bodies+=deflost;
                    config.villages--;
                    vdaptr->terr->side=0;
                    prfmsg(VILAT3,who);
               }
               else {
                    fight(vdaptr->village->guards,vdaptr->army->troops);
                    vdaptr->army->troops=defleft;
                    vdaptr->village->guards=atkleft;
                    if (ckdead(vdaptr->player,0L)) {
                         sprintf(tmp,"\33[0;31m Village %s destroyed the army of %s.",vdaptr->village->name,vdaptr->player->name);
                         addnews(tmp);
                         usrptr->substt=STATS5;
                         updvill(vill->id);
                         updterr(vdaptr->terr->id);
                         break;
                    }
                    prfmsg(VILAT2);
               }
               strcpy(vdaptr->prompt,"Command");
               prompt();
               updvill(vill->id);
               updterr(vdaptr->terr->id);
               break;
          case 504:
          case 505:
               if (!margc) {
                    vdaptr->qty=vdaptr->retst;
                    prf("Agreed, %d it is.",vdaptr->qty);
               }
               else {
                    vdaptr->qty=cncint();
               }
               if (badrange(vdaptr->qty,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               cncall();
               if (!vdaptr->qty) {
                    vdaptr->item++;
                    if (vdaptr->item < 4) {
                         asksell();
                    }
                    else {
                         askbuy();
                         break;
                    }
                    prf("\n");
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->army->load[vdaptr->item] >= vdaptr->qty) {
                         vdaptr->amount=200000000L;
                         usrptr->substt=507;
                         seloffer();
                         break;
                    }
                    prf("you do not have that many!\n");
                    outprf(usrnum);
                    vdaptr->item++;
                    if (vdaptr->item < 4) {
                         asksell();
                         break;
                    }
                    askbuy();
               }
               break;
          case 506:
               if (!margc) {
                    vdaptr->qty=vdaptr->retst;
                    prf("Agreed, %d it is.",vdaptr->qty);
               }
               else {
                    vdaptr->qty=cncint();
               }
               if (badrange(vdaptr->qty,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=500;
                    prompt();
               }
               else {
                    cncall();
                    cntempty();
                    if (!vdaptr->qty) {
                         vdaptr->item++;
                         if (vdaptr->item < 4) {
                              askbuy();
                         }
                         else {
                              usrptr->substt=500;
                         }
                         break;
                    }
                    if (vdaptr->qty <= vdaptr->empties) {
                         vdaptr->amount=0L;
                         usrptr->substt=508;
                         buyoffer();
                         break;
                    }
                    prf("you do not have that many empty wagons!\n");
                    outprf(usrnum);
                    vdaptr->item++;
                    if (vdaptr->item < 4) {
                         askbuy();
                         break;
                    }
                    usrptr->substt=500;
               }
               break;
          case 507:
               cncall();
               if (!margc) {
                    vdaptr->amount=vdaptr->cost;
                    bignum(vdaptr->cost);
                    prf("Agreed, %s it is.",who);
               }
               else {
                    vdaptr->amount=atol(margv[0]);
               }
               seloffer();
               break;
          case 508:
               cncall();
               if (!margc) {
                    vdaptr->amount=vdaptr->cost;
                    bignum(vdaptr->cost);
                    prf("Agreed, %s it is.",who);
               }
               else {
                    vdaptr->amount=atol(margv[0]);
               }
               buyoffer();
               break;
          case 590:
               prfmsg(ADDTO);
               outprf(usrnum);
               usrptr->substt=510;
               break;
          case 510:
               keyin=toupper(cncchr());
               vdaptr->sel=-1;
               if (keyin == 'G') {
                    vdaptr->sel=0;
               }
               if (keyin == 'W') {
                    vdaptr->sel=1;
               }
               if (keyin == 'S') {
                    vdaptr->sel=2;
               }
               if (keyin == 'I') {
                    vdaptr->sel=3;
               }
               if (vdaptr->sel > -1) {
                    prfmsg(ADDVILY);
                    outprf(usrnum);
                    usrptr->substt=511;
               }
               else {
                    usrptr->substt=500;
                    prompt();
               }
               break;
          case 511:
               vdaptr->line=cncint();
               eatline();
               if (vdaptr->line < 1) {
                    usrptr->substt=500;
                    prompt();
               }
               else if (badrange(vdaptr->line,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=500;
                    prompt();
               }
               else {
                    amt=(vdaptr->line*troopcst[vdaptr->sel]);
                    if (vdaptr->player->gold < amt) {
                         prfmsg(LOCOIN);
                         outprf(usrnum);
                    }
                    else {
                         prfmsg(VILUPGR,vdaptr->village->name);
                         outprf(usrnum);
                         addexper((long)((vdaptr->line/10)*vdaptr->sel));
                    }
                    usrptr->substt=500;
                    prompt();
               }
               break;
          case 515:
               keyin=toupper(cncchr());
               vdaptr->sel=-1;
               if (keyin == 'G') {
                    vdaptr->sel=0;
               }
               if (keyin == 'W') {
                    vdaptr->sel=1;
               }
               if (keyin == 'S') {
                    vdaptr->sel=2;
               }
               if (keyin == 'I') {
                    vdaptr->sel=3;
               }
               if (vdaptr->village->price[vdaptr->sel] < 0) {
                    prfmsg(VILM1);
                    usrptr->substt=500;
                    prompt();
               }
               else {
                    if (vdaptr->sel > -1) {
                         prfmsg(CASYAK1,vdaptr->castle->name);
                         outprf(usrnum);
                         usrptr->substt=516;
                         break;
                    }
                    usrptr->substt=500;
                    prompt();
               }
               break;
          case 516:
               strcpy(tmp,input);
               price=atol(tmp);
               eatline();
               if (vdaptr->castle->stores[vdaptr->sel] < price) {
                    prfmsg(NOTNUFF,vdaptr->castle->name,tmp,goods[vdaptr->sel]);
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               if (vdaptr->village->stock[vdaptr->sel] < price) {
                    prfmsg(NOTNUFV,vdaptr->village->name,tmp,goods[vdaptr->sel]);
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               vdaptr->qty=price;
               vdaptr->item=vdaptr->sel;
               usrptr->substt=517;
               prfmsg(CASELPR);
               outprf(usrnum);
               break;
          case 517:
               cncall();
               vdaptr->amount=atol(margv[0]);
               casoffer();
               break;
          case 550:
               keyin=cncchr();
               tavern(keyin);
               break;
          case 551:
               vdaptr->sel=cncint();
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
               }
               else {
                    eatline();
                    if (vdaptr->sel > vdaptr->empties) {
                         prfmsg(NOROOM);
                    }
                    else if (vdaptr->sel > vdaptr->village->peasants) {
                         prf("There are not %d peasants here.\n",vdaptr->sel);
                         bignum(vdaptr->village->peasants);
                         prf("there's only %s peasants here.\n",who);
                         if (vdaptr->village->peasants < 0L) {
                              vdaptr->village->peasants=(-1L*vdaptr->village->peasants);
                         }
                    }
                    else {
                         addexper(1L);
                         prfmsg(GOTPEAS);
                         vdaptr->army->load[4]+=vdaptr->sel;
                         vdaptr->village->peasants-=(long)vdaptr->sel;
                         updvill(vdaptr->village->id);
                         updarmy(vdaptr->army->id);
                    }
               }
               usrptr->substt=550;
               prompt();
               break;
          case 552:
               keyin=toupper(cncchr());
               strcpy(tmp,input);
               tmp[60]=0;
               sprintf(tmp,"%s:%s",vdaptr->player->name,tmp);
               addrumor(tmp);
               usrptr->substt=550;
               prompt();
               break;
          case 570:
               keyin=cncchr();
               guild(keyin);
               break;
          case 571:
               strcpy(tmp,input);
               price=atol(tmp);
               eatline();
               if (price < 1L) {
                    usrptr->substt=570;
                    prfmsg(NONEG);
                    prompt();
               }
               else {
                    if ((vdaptr->player->gold/swrdcost) < price) {
                         prfmsg(CASHLO);
                    }
                    else {
                         vdaptr->player->gold-=(price*swrdcost);
                         vdaptr->army->troops+=price;
                         bignum(price);
                         updplay(vdaptr->player->id);
                         updarmy(vdaptr->army->id);
                         prfmsg(GOTSOLD,who);
                    }
                    prompt();
                    usrptr->substt=570;
               }
               break;
          case 580:
               keyin=cncchr();
               equipmen(keyin);
               break;
          case 581:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
               }
               else {
                    if (badrange(vdaptr->sel,0,30000)) {
                         prf("%s",tmp);
                    }
                    else {
                         if ((100L*vdaptr->sel) > vdaptr->player->gold) {
                              prfmsg(CASHLO);
                         }
                         else {
                              prfmsg(AQUIRE,vdaptr->sel,"scouts");
                              vdaptr->army->scouts+=vdaptr->sel;
                              vdaptr->player->gold-=(100L*vdaptr->sel);
                              updplay(vdaptr->player->id);
                              updarmy(vdaptr->army->id);
                         }
                    }
               }
               usrptr->substt=580;
               prompt();
               break;
          case 582:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
               }
               else {
                    if ((500L*vdaptr->sel) > vdaptr->player->gold) {
                         prfmsg(CASHLO);
                    }
                    else {
                         prfmsg(AQUIRE,vdaptr->sel,"spies");
                         vdaptr->army->spies+=vdaptr->sel;
                         vdaptr->player->gold-=(500L*vdaptr->sel);
                         updplay(vdaptr->player->id);
                         updarmy(vdaptr->army->id);
                    }
               }
               usrptr->substt=580;
               prompt();
               break;
          case 583:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
               }
               else {
                    if ((vdaptr->sel*bowcost) > vdaptr->player->gold) {
                         prfmsg(CASHLO);
                    }
                    else {
                         prfmsg(AQUIRE,vdaptr->sel,"armor");
                         vdaptr->army->armor+=vdaptr->sel;
                         vdaptr->player->gold-=(long)(vdaptr->sel*bowcost);
                         updplay(vdaptr->player->id);
                         updarmy(vdaptr->army->id);
                    }
               }
               usrptr->substt=580;
               prompt();
               break;
          case 584:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'Y') {
                    prfmsg(GRIF1);
                    usrptr->substt=580;
                    prompt();
                    return;
               }
               if (vdaptr->army->griffin > 0) {
                    prfmsg(GRIF2,vdaptr->army->name);
                    usrptr->substt=580;
                    prompt();
                    return;
               }
               if (vdaptr->player->gold < 100000L) {
                    prfmsg(CASHLO);
               }
               else {
                    prfmsg(GRIF3,vdaptr->army->name);
                    vdaptr->army->griffin=1;
                    vdaptr->player->gold-=100000L;
                    updplay(vdaptr->player->id);
                    updarmy(vdaptr->army->id);
               }
               usrptr->substt=580;
               prompt();
               break;
          case 585:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (vdaptr->sel < 0 || vdaptr->sel > 400) {
                    prf("You can't buy %d wagons!",vdaptr->sel);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (((long)vdaptr->sel*soldcost) > vdaptr->player->gold) {
                    prfmsg(CASHLO);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               prfmsg(AQUIRE,vdaptr->sel,"wagons");
               usrptr->substt=588;
               prf("\nAre these wagons for Army %s ? (Y/N) : ",vdaptr->army->name);
               outprf(usrnum);
               break;
          case 586:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
               }
               else {
                    if ((5000L*vdaptr->sel) > vdaptr->player->gold) {
                         prfmsg(CASHLO);
                    }
                    else {
                         prfmsg(AQUIRE,vdaptr->sel,"invisibility potions");
                         vdaptr->player->gold-=(5000L*vdaptr->sel);
                         updplay(vdaptr->player->id);
                    }
               }
               usrptr->substt=580;
               prompt();
               break;
          case 587:
               vdaptr->sel=cncint();
               eatline();
               if (vdaptr->sel < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=580;
                    prompt();
                    break;
               }
               if ((20000L*vdaptr->sel) > vdaptr->player->gold) {
                    prfmsg(CASHLO);
               }
               else {
                    prfmsg(AQUIRE,vdaptr->sel,"traps");
                    vdaptr->player->gold-=(20000L*vdaptr->sel);
                    updplay(vdaptr->player->id);
                    updarmy(vdaptr->army->id);
               }
               usrptr->substt=580;
               prompt();
               break;
          case 588:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    usrptr->substt=580;
                    if ((vdaptr->army->carts+vdaptr->sel) > 400) {
                         prfmsg(BIGCART);
                    }
                    else {
                         vdaptr->army->carts+=vdaptr->sel;
                         vdaptr->player->gold-=((long)vdaptr->sel*soldcost);
                         updplay(vdaptr->player->id);
                         updarmy(vdaptr->army->id);
                    }
                    prompt();
               }
               if (keyin != 'N') {
                    break;
               }
               else {
                    prfmsg(NEWARMY,ranks[vdaptr->player->rank],vdaptr->player->name);
                    outprf(usrnum);
                    usrptr->substt=589;
                    break;
               }
               break;
          case 589:
               input[30]=0;
               vdaptr->word=cncwrd();
               strcpy(vdaptr->word,input);
               if (vdaptr->word[0] == 0) {
                    prfmsg(NEEDTXT);
                    outprf(usrnum);
               }
               else {
                    eatline();
                    i=1;
                    army=ptrblok(armyblk,1);
                    while (!(i >= narmys) && army->name[0] != 0) {
                         army=ptrblok(armyblk,i);
                         if (army->name[0] != 0) {
                              i++;
                         }
                    }
                    if (i < narmys) {
                         strcpy(army->name,input);
                         vdaptr->player->gold-=(long)(vdaptr->sel*soldcost);
                         army->terr=vdaptr->player->terr;
                         army->carts=vdaptr->sel;
                         for (i=0 ; i < 6 ; i++) {
                              army->load[i]=0;
                         }
                         army->armor=0;
                         army->scouts=0;
                         army->spies=0;
                         army->troops=0L;
                         army->griffin=0;
                         army->potions=0;
                         army->kills=0;
                         army->player=-1;
                         army->owner=vdaptr->find;
                         prfmsg(NEWARM,army->name);
                         usrptr->substt=580;
                         vdaptr->army=ptrblok(armyblk,army->id);
                         updplay(vdaptr->player->id);
                         updarmy(army->id);
                         prompt();
                         break;
                    }
                    prf("There are no more available army spots ANDY NEED BETTER TEXT HERE, give back moola.\n");
                    prompt();
                    usrptr->substt=580;
               }
               break;
          case 592:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    prfmsg(STAYVIL);
                    outprf(usrnum);
                    vdaptr->village->guest=vdaptr->player->id;
                    vdaptr->player->castle=-vdaptr->village->id;
                    vdaptr->player->online=-1;
                    updplay(vdaptr->player->id);
                    updvill(vdaptr->village->id);
                    rstmbk();
                    usaptr->scnbrk=vdaptr->syssbk;
                    if (!vdaptr->echo) {
                         usaptr->flags=usaptr->flags-ONEMIN;
                         return(0);
                    }
                    return(0);
               }
               usrptr->substt=500;
               prompt();
               break;
          case 593:
               keyin=toupper(cncchr());
               if (keyin == 'G') {
                    vdaptr->sel=0;
               }
               else if (keyin == 'W') {
                    vdaptr->sel=1;
               }
               else if (keyin == 'S') {
                    vdaptr->sel=2;
               }
               else if (keyin == 'I') {
                    vdaptr->sel=3;
               }
               else {
                    usrptr->substt=500;
                    prompt();
                    break;
               }
               if (!regbad) {
                    prf("\nUpgrade Amount?");
               }
               else {
                    prfmsg(LAMEYAK);
               }
               outprf(usrnum);
               usrptr->substt=594;
               break;
          case 594:
               i=cncint();
               eatline();
               if (i < 1) {
                    prfmsg(NONEG);
                    usrptr->substt=500;
                    prompt();
               }
               else {
                    if (badrange(i,0,30000)) {
                         prf("%s",tmp);
                         usrptr->substt=500;
                         prompt();
                         break;
                    }
                    if ((vdaptr->village->maxstk[vdaptr->sel]+i) > 100000L) {
                         prfmsg(VILMAX);
                         usrptr->substt=500;
                         prompt();
                         break;
                    }
                    if ((i*troopcst[vdaptr->sel]) > vdaptr->player->gold) {
                         prfmsg(NOUPV);
                         usrptr->substt=500;
                         prompt();
                    }
                    else {
                         vdaptr->player->gold-=(long)(i*troopcst[vdaptr->sel]);
                         vdaptr->village->maxstk[vdaptr->sel]+=(long)i;
                         updvill(vdaptr->village->id);
                         usrptr->substt=500;
                         prompt();
                    }
               }
               break;
          case 600:
               vdaptr->word=cncwrd();
               keyin=toupper(margv[0][0]);
               eatline();
               casmenu(keyin);
               break;
          case 601:
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'T') {
                    vdaptr->empties=1;
                    prf("\nTake from Grain, Wood, Stone, Iron (G/W/S/I)? :");
                    outprf(usrnum);
                    usrptr->substt=602;
               }
               else if (keyin == 'L') {
                    vdaptr->empties=2;
                    prf("\nLeave in Grain, Wood, Stone, Iron (G/W/S/I)? : ");
                    outprf(usrnum);
                    usrptr->substt=602;
               }
               else {
                    usrptr->substt=600;
                    prompt();
               }
               break;
          case 602:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'G' && vdaptr->key != 'W' && vdaptr->key != 'S' && vdaptr->key != 'I') {
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               if (vdaptr->empties == 1) {
                    prf("\nHow many shall we Take ? : ");
               }
               else {
                    prf("\nHow many shall we Leave ? : ");
               }
               usrptr->substt=603;
               eatline();
               outprf(usrnum);
               break;
          case 603:
               vdaptr->sel=cncint();
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
                    prompt();
               }
               else {
                    eatline();
                    if (vdaptr->key == 'G') {
                         i=0;
                    }
                    else if (vdaptr->key == 'W') {
                         i=1;
                    }
                    else if (vdaptr->key == 'S') {
                         i=2;
                    }
                    else if (vdaptr->key == 'I') {
                         i=3;
                    }
               else {
                    i=0;
               }
                    if (vdaptr->empties == 1) {
                         if (vdaptr->sel > vdaptr->castle->workers[i]) {
                              prf("\nThere are less than %d peasants to take from %s.\n",vdaptr->sel,goods[i]);
                              usrptr->substt=600;
                              prompt();
                              break;
                         }
                         cntempty();
                         if (vdaptr->empties < vdaptr->sel) {
                              prf("\nYou only have %d empty wagons.\n",vdaptr->empties);
                              usrptr->substt=600;
                              prompt();
                              break;
                         }
                         prf("\nYou take %d peasants from %s.\n",vdaptr->sel,goods[i]);
                         vdaptr->castle->workers[i]-=(long)vdaptr->sel;
                         vdaptr->army->load[4]=vdaptr->army->load[4]+vdaptr->sel;
                         updcast(vdaptr->castle->id);
                         updarmy(vdaptr->army->id);
                         usrptr->substt=600;
                         prompt();
                         break;
                    }
                    if (vdaptr->army->load[4] < vdaptr->sel) {
                         prf("\nYou have only %d wagons full of peasants.\n",vdaptr->army->load[4]);
                         prompt();
                         usrptr->substt=600;
                         break;
                    }
                    prf("\nYou put %d peasants to work in %s.\n",vdaptr->sel,goods[i]);
                    vdaptr->army->load[4]-=vdaptr->sel;
                    vdaptr->castle->workers[i]+=(long)vdaptr->sel;
                    updcast(vdaptr->castle->id);
                    updarmy(vdaptr->army->id);
                    usrptr->substt=600;
                    prompt();
               }
               break;
          case 604:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'T') {
                    prf("\nTake how many soldiers? : ");
                    outprf(usrnum);
                    usrptr->substt=605;
               }
               else if (vdaptr->key == 'L') {
                    prf("\nLeave how many soldiers? : ");
                    outprf(usrnum);
                    usrptr->substt=605;
               }
               else {
                    usrptr->substt=600;
                    prompt();
               }
               break;
          case 605:
               vdaptr->sel=cncint();
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               eatline();
               usrptr->substt=600;
               if (vdaptr->key == 'T') {
                    if (vdaptr->sel > vdaptr->castle->troops) {
                         prf("\nThere are not that many soldiers in Castle %s.\n",vdaptr->castle->name);
                         prompt();
                         break;
                    }
                    if ((vdaptr->army->troops+vdaptr->sel) > (100L*vdaptr->army->carts)) {
                         prf("\nThe army %s lacks enough wagons to support so many soldiers.\n",vdaptr->army->name);
                         prompt();
                         break;
                    }
                    vdaptr->army->troops+=(long)vdaptr->sel;
                    vdaptr->castle->troops-=(long)vdaptr->sel;
                    updcast(vdaptr->castle->id);
                    updarmy(vdaptr->army->id);
                    prompt();
                    break;
               }
               if (vdaptr->sel > vdaptr->army->troops) {
                    prf("\nThere are not that many soldiers in the Army %s.\n",vdaptr->army->name);
                    prompt();
                    break;
               }
               if ((vdaptr->castle->troops+vdaptr->sel) > 10000000L) {
                    prf("\nThe castle %s cannot hold so many soldiers.\n",vdaptr->castle->name);
                    prompt();
                    break;
               }
               vdaptr->castle->troops+=(long)vdaptr->sel;
               vdaptr->army->troops-=(long)vdaptr->sel;
               updarmy(vdaptr->army->id);
               updcast(vdaptr->castle->id);
               prompt();
               break;
          case 606:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'T') {
                    prf("\nHow much gold is to be put in the treasury? : ");
                    outprf(usrnum);
                    usrptr->substt=607;
               }
               else if (vdaptr->key == 'F') {
                    prf("\nHow much gold is to be taken from the treasury? : ");
                    outprf(usrnum);
                    usrptr->substt=607;
               }
               else {
                    usrptr->substt=600;
                    prompt();
               }
               break;
          case 607:
               vdaptr->sel=cncint();
               if (badrange(vdaptr->sel,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               eatline();
               vdaptr->amount=atol(input);
               usrptr->substt=600;
               if (vdaptr->key == 'T') {
                    if (vdaptr->amount > vdaptr->player->gold) {
                         prf("\nYou have not that much gold on hand.\n");
                         prompt();
                         break;
                    }
                    vdaptr->player->gold-=vdaptr->amount;
                    vdaptr->castle->gold+=vdaptr->amount;
                    updcast(vdaptr->castle->id);
                    updplay(vdaptr->player->id);
                    prompt();
                    break;
               }
               if (vdaptr->amount > vdaptr->castle->gold) {
                    prf("\nThere is not that much gold in the treasury.\n");
                    prompt();
                    break;
               }
               vdaptr->player->gold+=vdaptr->amount;
               vdaptr->castle->gold-=vdaptr->amount;
               updcast(vdaptr->castle->id);
               updplay(vdaptr->player->id);
               prompt();
               break;
          case 608:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'G' && vdaptr->key != 'W' && vdaptr->key != 'S' && vdaptr->key != 'I') {
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               if (vdaptr->key == 'G') {
                    vdaptr->sel=0;
               }
               else if (vdaptr->key == 'W') {
                    vdaptr->sel=1;
               }
               else if (vdaptr->key == 'S') {
                    vdaptr->sel=2;
               }
               else if (vdaptr->key == 'I') {
                    vdaptr->sel=3;
               }
               else {
                    vdaptr->sel=0;
               }
               cntempty();
               prfmsg(MOVE3,goods[vdaptr->sel],vdaptr->empties);
               outprf(usrnum);
               usrptr->substt=611;
               break;
          case 609:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'G' && vdaptr->key != 'W' && vdaptr->key != 'S' && vdaptr->key != 'I') {
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               if (vdaptr->key == 'G') {
                    vdaptr->sel=0;
               }
               else if (vdaptr->key == 'W') {
                    vdaptr->sel=1;
               }
               else if (vdaptr->key == 'S') {
                    vdaptr->sel=2;
               }
               else if (vdaptr->key == 'I') {
                    vdaptr->sel=3;
               }
               else {
                    vdaptr->sel=0;
               }
               cntempty();
               prfmsg(MOVE2,goods[vdaptr->sel],vdaptr->empties);
               outprf(usrnum);
               usrptr->substt=612;
               break;
          case 610:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'G' && vdaptr->key != 'W' && vdaptr->key != 'S' && vdaptr->key != 'I') {
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               if (vdaptr->key == 'G') {
                    vdaptr->sel=0;
               }
               else if (vdaptr->key == 'W') {
                    vdaptr->sel=1;
               }
               else if (vdaptr->key == 'S') {
                    vdaptr->sel=2;
               }
               else if (vdaptr->key == 'I') {
                    vdaptr->sel=3;
               }
               else {
                    vdaptr->sel=0;
               }
               prfmsg(MOVE1);
               usrptr->substt=613;
               outprf(usrnum);
               break;
          case 611:
               i=cncint();
               if (badrange(i,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
               }
               else {
                    eatline();
                    usrptr->substt=600;
                    if (i > vdaptr->castle->stores[vdaptr->sel]) {
                         prfmsg(ONLY2,goods[vdaptr->sel],vdaptr->castle->name);
                         prompt();
                         break;
                    }
                    cntempty();
                    if (vdaptr->empties < i) {
                         prfmsg(ONLY1,vdaptr->empties,vdaptr->army->name);
                    }
                    else if (i > 0) {
                         vdaptr->army->load[vdaptr->sel]+=i;
                         vdaptr->castle->stores[vdaptr->sel]-=(long)i;
                         updcast(vdaptr->castle->id);
                         updarmy(vdaptr->army->id);
                         prfmsg(YULOAD,i,goods[vdaptr->sel]);
                    }
                    else {
                         prfmsg(RETHINK);
                    }
               }
               prompt();
               break;
          case 612:
               i=cncint();
               if (badrange(i,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               eatline();
               usrptr->substt=600;
               if ((long)vdaptr->army->load[vdaptr->sel] < (long)i) {
                    prf("\nWe do not have %d wagons of %s sire!",i,goods[vdaptr->sel]);
                    prompt();
                    break;
               }
               vdaptr->army->load[vdaptr->sel]-=i;
               vdaptr->castle->stores[vdaptr->sel]+=(long)i;
               updarmy(vdaptr->army->id);
               updcast(vdaptr->castle->id);
               prf("\nYou unload %d wagons full of %s.",i,goods[vdaptr->sel]);
               prompt();
               break;
          case 613:
               vdaptr->buf[0]=vdaptr->key;
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key != 'G' && vdaptr->key != 'W' && vdaptr->key != 'S' && vdaptr->key != 'I') {
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               if (vdaptr->key == 'G') {
                    vdaptr->qty=0;
               }
               else if (vdaptr->key == 'W') {
                    vdaptr->qty=1;
               }
               else if (vdaptr->key == 'S') {
                    vdaptr->qty=2;
               }
               else if (vdaptr->key == 'I') {
                    vdaptr->qty=3;
               }
               else {
                    vdaptr->qty=0;
               }
               prf("\nHow many peasants shall we move? : ");
               usrptr->substt=614;
               outprf(usrnum);
               break;
          case 614:
               i=cncint();
               if (badrange(i,0,30000)) {
                    prf("%s",tmp);
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               eatline();
               if (vdaptr->castle->workers[vdaptr->sel] < 0L) {
                    vdaptr->castle->workers[vdaptr->sel]=(-1L*vdaptr->castle->workers[vdaptr->sel]);
               }
               if (i > vdaptr->castle->workers[vdaptr->sel]) {
                    bignum(vdaptr->castle->stores[vdaptr->sel]);
                    prfmsg(SLUG1,goods[vdaptr->sel]);
                    usrptr->substt=600;
                    prompt();
                    break;
               }
               vdaptr->castle->workers[vdaptr->sel]-=(long)i;
               vdaptr->castle->workers[vdaptr->qty]+=(long)i;
               updcast(vdaptr->castle->id);
               prfmsg(SLUGWORK);
               usrptr->substt=600;
               prompt();
               break;
          case 616:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    upgcast();
               }
               else {
                    usrptr->substt=600;
                    prompt();
               }
               break;
          case 617:
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    prfmsg(STAYCAS);
                    outprf(usrnum);
                    vdaptr->player->castle=vdaptr->castle->id;
                    vdaptr->player->online=-1;
                    updplay(vdaptr->player->id);
                    rstmbk();
                    usaptr->scnbrk=vdaptr->syssbk;
                    if (!vdaptr->echo) {
                         usaptr->flags=usaptr->flags-ONEMIN;
                         return(0);
                    }
                    return(0);
               }
               prompt();
               break;
          case 618:
               i=vdaptr->player->id;
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'A') {
                    i=vdaptr->player->alliance+1000;
               }
               vdaptr->castle->owner=i;
               usrptr->substt=600;
               updcast(vdaptr->castle->id);
               prfmsg(CASCLAM);
               prompt();
               break;
          case 619:
               prfmsg(CASKIL,vdaptr->castle->name);
               cast=ptrblok(castblk,vdaptr->castle->id);
               cast->terr=0;
               strcpy(cast->name,"NADA");
               cast->owner=0;
               for (j=0 ; j < 6 ; j++) {
                    cast->stores[j]=0L;
                    cast->workers[j]=0L;
               }
               cast->troops=0L;
               cast->archers=0L;
               cast->plating=0L;
               cast->level=0;
               cast->building=0;
               cast->gold=0L;
               cast->gravwell=0;
               cast->invis=0;
               cast->moat=0;
               cast->arms=0;
               cast->saveday=0;
               cast->savehour=0;
               vdaptr->terr->castle=0;
               vdaptr->castle->name[0]=0;
               vdaptr->terr->bodies+=atklost;
               vdaptr->terr->bodies+=deflost;
               usrptr->substt=300;
               config.castles--;
               strcpy(vdaptr->prompt,"Command");
               updcast(vdaptr->castle->id);
               updterr(vdaptr->terr->id);
               addexper((long)((vdaptr->castle->level+1)*100));
               updplay(vdaptr->player->id);
               prompt();
               break;
          case 620:
               vdaptr->sel=cncint();
               if (vdaptr->sel > -1 && vdaptr->sel < 101) {
                    vdaptr->castle->arms=vdaptr->sel;
                    prfmsg(DEFSET);
               }
               else {
                    prfmsg(NONEG);
               }
               usrptr->substt=600;
               prompt();
               break;
          case 700:
               vdaptr->key=toupper(cncchr());
               setmenu(vdaptr->key);
               break;
          case 701:
               i=cncint();
               eatline();
               if (i < 0 || i > 30000) {
                    prfmsg(NONEG);
                    usrptr->substt=700;
                    prompt();
                    break;
               }
               vdaptr->player->channel=i;
               prf("\nChannel set to: %d\n",vdaptr->player->channel);
               usrptr->substt=700;
               prompt();
               break;
          case 702:
               sprintf(tmp,"\33[1;36m%s announces:",vdaptr->player->name);
               addnews(tmp);
               vdaptr->word=cncwrd();
               strcpy(stance,input);
               stance[78]=0;
               eatline();
               sprintf(tmp,"\33[1;37m%s",stance);
               addnews(tmp);
               usrptr->substt=700;
               prompt();
               break;
          case 703:
               strcpy(vdaptr->prompt,"Settings");
               if (vdaptr->nextst != 700) {
                    strcpy(vdaptr->prompt,"Command");
               }
               usrptr->substt=vdaptr->nextst;
               eatline();
               prompt();
               break;
          case 704:
               input[30]=0;
               strcpy(vdaptr->word,input);
               eatline();
               vdaptr->sel=1;
               usrptr->substt=705;
               play=ptrblok(playblk,1);
               while (!(vdaptr->sel >= nplays) && !samein(vdaptr->word,play->name)) {
                    vdaptr->sel++;
                    play=ptrblok(playblk,vdaptr->sel);
               }
               if (vdaptr->sel < nplays && samein(vdaptr->word,play->name)) {
                    prf("\n%s? (Y/N)",play->name);
                    outprf(usrnum);
                    usrptr->substt=705;
               }
               else {
                    prf("\nCouldn`t find anyone by that name.\n");
                    outprf(usrnum);
                    usrptr->substt=700;
                    prompt();
               }
               break;
          case 705:
               keyin=toupper(cncchr());
               eatline();
               if (keyin == 'Y') {
                    play=ptrblok(playblk,vdaptr->sel);
                    strcpy(vdaptr->numbuf,play->name);
                    usrptr->substt=706;
                    prfmsg(ENTBLANK);
                    strcpy(vdaptr->buf,vdaptr->player->name);
                    outprf(usrnum);
               }
               else {
                    vdaptr->sel++;
                    play=ptrblok(playblk,vdaptr->sel);
                    while (vdaptr->sel < nplays && !samein(vdaptr->word,play->name)) {
                         vdaptr->sel++;
                         play=ptrblok(playblk,vdaptr->sel);
                    }
                    if (vdaptr->sel < nplays && samein(vdaptr->word,play->name)) {
                         prf("\n%s? (Y/N)",play->name);
                         outprf(usrnum);
                         strcpy(vdaptr->numbuf,play->name);
                         usrptr->substt=705;
                    }
                    else {
                         prf("\nNo more matches.\n");
                         outprf(usrnum);
                         usrptr->substt=700;
                         prompt();
                    }
               }
               break;
          case 706:
               memset(vdaptr->text,0,80);
               strcpy(vdaptr->text,input);
               eatline();
               vdaptr->text[78]=0;
               if (vdaptr->text[1] == 0) {
                    usrptr->substt=700;
                    if (vdaptr->buf[0] > 31) {
                         prf("\nCANCELLED\n");
                    }
                    else {
                         prf("\nSAVED\n");
                    }
                    prompt();
                    break;
               }
               sendmsg(vdaptr->numbuf,vdaptr->buf,vdaptr->text);
               for (i=0 ; i < 5 ; i++) {
                    vdaptr->buf[i]=10;
               }
               break;
          case 707:
               keyin=toupper(cncchr());
               prf("\33[0;34;40m\33[2J\n");
               vdaptr->nextst=700;
               eatline();
               btuinj(usrnum,240);
               outprf(usrnum);
               if (keyin == 'A') {
                    vdaptr->newsno=news1->first;
               }
               else {
                    vdaptr->newsno=config.newscnt;
               }
               usrptr->substt=903;
               break;
          case 708:
               keyin=toupper(cncchr());
               usrptr->substt=700;
               if (vdaptr->player->alliance < 1) {
                    keyin=80;
               }
               vdaptr->army->owner=(keyin == 'A' ? vdaptr->player->alliance+1000 : vdaptr->player->id);
               eatline();
               prompt();
               break;
          case 899:
               usrptr->substt=INF2;
               nospace=0;
               if (findplay() == 1) {
                    vdaptr->player->online=usrnum;
                    i=(config.day/30)+1000;
                    j=(config.day%30);
                    k=((config.day/30)%12);
                    vdaptr->ansifl=usaptr->ansifl;
                    if (vdaptr->player->flags&1) {
                         usaptr->ansifl=1;
                    }
                    else {
                         usaptr->ansifl=0;
                    }
                    prfmsg(WELCOME,vdaptr->player->name,j,months[k],i,"1.00.2");
                    if (vdaptr->player->deaths > config.maxdeath) {
                         prfmsg(DIE2MUCH);
                         outprf(usrnum);
                         usrptr->substt=STATS5;
                         break;
                    }
                    pause();
                    outprf(usrnum);
                    vdaptr->word=cncwrd();
               }
               vdaptr->key=cncchr();
               if (nospace > 0) {
                    usaptr->scnbrk=vdaptr->syssbk;
                    if (!vdaptr->echo) {
                         usaptr->flags=usaptr->flags-ONEMIN;
                         return(0);
                    }
                    return(0);
               }
               nospace=0;
               eatline();
               break;
          case 900:
               input[30]=0;
               vdaptr->word=cncwrd();
               strcpy(vdaptr->word,input);
               if (vdaptr->terr->id < 11 || vdaptr->terr->id > (nterrs-11) || vdaptr->terr->id == (nterrs/2)) {
                    prfmsg(NONAME);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               if (vdaptr->player->gold < 200000L) {
                    prfmsg(CLAIMCS);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               if (vdaptr->terr->claimant) {
                    play=ptrblok(playblk,vdaptr->terr->claimant);
                    sprintf(tmp,"%s was claimed by %s, you've lost 300 Exp!",vdaptr->terr->name,vdaptr->player->name);
                    play->exper-=300L;
                    if (play->exper < 0L) {
                         play->exper=0L;
                    }
                    telowner(vdaptr->terr->claimant,tmp);
               }
               strcpy(vdaptr->terr->name,input);
               vdaptr->terr->claimant=vdaptr->player->id;
               if (!vdaptr->terr->name) {
                    prfmsg(RETHINK);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               vdaptr->player->gold-=200000L;
               eatline();
               prfmsg(TERNAMED);
               if (vdaptr->player->align > 0L) {
                    vdaptr->terr->side=1;
                    addexper(200L);
               }
               else {
                    if (vdaptr->player->align < 0L) {
                         vdaptr->terr->side=2;
                         addexper(200L);
                         updterr(vdaptr->terr->id);
                         begdesc();
                         prompt();
                         usrptr->substt=300;
                         break;
                    }
                    vdaptr->terr->side=0;
               }
               updterr(vdaptr->terr->id);
               begdesc();
               prompt();
               usrptr->substt=300;
               break;
          case 901:
               vdaptr->word=cncwrd();
               input[30]=0;
               strcpy(vdaptr->player->name,input);
               if (vdaptr->player->name[0] == 0) {
                    prfmsg(NEEDTXT);
                    outprf(usrnum);
               }
               else {
                    eatline();
                    k=1;
                    for (i=0 ; i < nplays ; i++) {
                         play=ptrblok(playblk,i);
                         if (vdaptr->player->id != play->id && k) {
                              k=strcmp(vdaptr->player->name,play->name);
                         }
                    }
                    if (!k) {
                         prfmsg(SAMENAM);
                         outprf(usrnum);
                         break;
                    }
                    vdaptr->player->name[0]=toupper(vdaptr->player->name[0]);
                    k=7;
                    for (i=0 ; i < nplays ; i++) {
                         play=ptrblok(playblk,i);
                         if (vdaptr->player->id != i && k) {
                              k=strcmp(vdaptr->player->name,play->name);
                         }
                    }
                    if (!k) {
                         prfmsg(NAMETAK);
                         outprf(usrnum);
                         break;
                    }
                    if (vdaptr->player->name[0] == 0) {
                         break;
                    }
                    prfmsg(NAMARMY,vdaptr->player->name);
                    outprf(usrnum);
                    usrptr->substt=902;
               }
               break;
          case 902:
               input[30]=0;
               vdaptr->word=cncwrd();
               strcpy(vdaptr->word,input);
               if (vdaptr->word[0] == 0) {
                    prfmsg(NEEDTXT);
                    outprf(usrnum);
                    break;
               }
               input[30]=0;
               eatline();
               strcpy(vdaptr->army->name,input);
               vdaptr->player->terr=1;
               vdaptr->army->terr=vdaptr->player->terr;
               updarmy(vdaptr->army->id);
               vdaptr->terr=ptrblok(terrblk,vdaptr->player->terr);
               prfmsg(NEWHI,vdaptr->player->name,vdaptr->army->name,vdaptr->terr->name);
               pause();
               outprf(usrnum);
               usrptr->substt=INF2;
               break;
          case 903:
               eatline();
               vdaptr->newsno=news1->first;
               break;
          case 904:
               eatline();
               vdaptr->newsno=news2->first;
               break;
          case 905:
               keyin=toupper(cncchr());
               strcpy(tmp,input);
               tmp[78]=0;
               sprintf(tmp,"%s:%s",vdaptr->player->name,tmp);
               addrumor(tmp);
               eatline();
               prfmsg(RUMYA);
               usrptr->substt=550;
               prompt();
               break;
          case 906:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == '1' || vdaptr->key == '2') {
                    vdaptr->sel=0;
                    usrptr->substt=907;
                    btuinj(usrnum,240);
               }
               else {
                    usrptr->substt=700;
                    prompt();
               }
               break;
          case 907:
               vdaptr->key=toupper(cncchr());
               usrptr->substt=906;
               prfmsg(DUMPMEN);
               outprf(usrnum);
               break;
          case 997:
               usrptr->substt=vdaptr->retst;
               vdaptr->sel=nplays;
               if (usrptr->substt == INF1) {
                    if (config.chagold < config.ordgold) {
                         prfmsg(HYPE2);
                    }
                    else {
                         prfmsg(HYPE);
                    }
                    outprf(usrnum);
               }
               else {
                    pause();
                    outprf(usrnum);
               }
               break;
          case 998:
               vdaptr->word=cncwrd();
               vdaptr->amount=atol(margv[0]);
               seloffer();
               break;
          case 999:
               keyin=toupper(cncchr());
               vdaptr->page=0;
               if (keyin == 'Y') {
                    vdaptr->page=1;
                    usrptr->substt=vdaptr->retst;
                    prf(vdaptr->numbuf);
                    outprf(usrnum);
               }
               else {
                    usrptr->substt=vdaptr->line;
                    prf(vdaptr->text);
                    outprf(usrnum);
               }
               break;
          case 1000:
               keyin=cncchr();
               break;
          case 2000:
               keyin=toupper(cncchr());
               if (gen_haskey(godkey,usrnum,usrptr)) {
                    vdaptr->page=0;
                    sysmenu(keyin);
               }
               else {
                    usrptr->substt=300;
                    prompt();
               }
               break;
          case 3000:
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               if (toupper(input[0]) == 'X') {
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               vdaptr->word=cncnum();
               strcpy(vdaptr->numbuf,vdaptr->word);
               cncall();
               inpconf();
               break;
          case 3001:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > nalls) {
                    prfmsg(SYSNANA,"Alliance",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3002;
                    begally();
               }
               break;
          case 3002:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpally();
               if (vdaptr->page == 1) {
                    usrptr->substt=3005;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3003:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > ncasts) {
                    prfmsg(SYSNANA,"Castle",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3004;
                    begcast();
               }
               break;
          case 3004:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpcast();
               if (vdaptr->page == 1) {
                    usrptr->substt=3006;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3005:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savally();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3006:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savcast();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3009:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > nplays) {
                    prfmsg(SYSNANA,"Player",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3007;
                    begplay();
               }
               break;
          case 3007:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpplay();
               if (vdaptr->page == 1) {
                    usrptr->substt=3008;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3008:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savplay();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3010:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > narmys) {
                    prfmsg(SYSNANA,"Army",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3011;
                    begarmy();
               }
               break;
          case 3011:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inparmy();
               if (vdaptr->page == 1) {
                    usrptr->substt=3012;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3012:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savarmy();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3013:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > nvills) {
                    prfmsg(SYSNANA,"Village",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3014;
                    begvill();
               }
               break;
          case 3014:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpvill();
               if (vdaptr->page == 1) {
                    usrptr->substt=3015;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3015:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savvill();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3016:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > nterrs) {
                    prfmsg(SYSNANA,"Terrain",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3017;
                    begterr();
               }
               break;
          case 3017:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpterr();
               if (vdaptr->page == 1) {
                    usrptr->substt=3018;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3018:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savterr();
                    usrptr->substt=2000;
                    prf("\33[2J");
                    cncall();
                    prompt();
                    break;
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 3019:
               vdaptr->i=cncint();
               eatline();
               if (vdaptr->i < 1 || vdaptr->i > ncrits) {
                    prfmsg(SYSNANA,"Critter",vdaptr->i);
                    usrptr->substt=2000;
                    prompt();
               }
               else {
                    usrptr->substt=3020;
                    begcrit();
               }
               break;
          case 3020:
               input[30]=0;
               memset(vdaptr->numbuf,0,80);
               vdaptr->numbuf[0]=0;
               strcpy(vdaptr->numbuf,input);
               vdaptr->word=cncnum();
               cncall();
               inpcrit();
               if (vdaptr->page == 1) {
                    usrptr->substt=3021;
                    prf("\33[1;15m\33[22;1HSave Changes (Y/N)?");
                    cncall();
                    outprf(usrnum);
               }
               else {
                    if (vdaptr->page != -1) {
                         break;
                    }
                    usrptr->substt=2000;
                    prf("\33[2J");
                    prompt();
               }
               break;
          case 3021:
               vdaptr->key=toupper(cncchr());
               if (vdaptr->key == 'Y') {
                    savcrit();
               }
               usrptr->substt=2000;
               prf("\33[2J");
               cncall();
               prompt();
               break;
          case 4000:
               resetnow=0;
               keyin=toupper(cncchr());
               if (keyin == 'Y') {
                    prfmsg(REROLL1);
                    outprf(usrnum);
                    usrptr->substt=4001;
               }
               else {
                    usrptr->substt=300;
                    prompt();
               }
               break;
          case 4001:
               newterrs=cncint();
               eatline();
               if (newterrs < 20 || newterrs > 5000) {
                    prfmsg(REROLL1);
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL2);
               outprf(usrnum);
               usrptr->substt=4002;
               break;
          case 4002:
               newplays=cncint();
               eatline();
               if (newplays < 20 || newplays > 300) {
                    prfmsg(REROLL2);
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL3,(newterrs/2));
               outprf(usrnum);
               usrptr->substt=4003;
               break;
          case 4003:
               newvills=cncint();
               eatline();
               if (newvills < 20 || (newterrs/2) < newvills) {
                    prfmsg(REROLL3,(newterrs/2));
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL4,newvills);
               outprf(usrnum);
               usrptr->substt=4004;
               break;
          case 4004:
               newbuilt=cncint();
               eatline();
               if (newvills < 20 || newvills > newvills) {
                    prfmsg(REROLL4,newvills);
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL5,newplays);
               outprf(usrnum);
               usrptr->substt=4005;
               break;
          case 4005:
               newalls=cncint();
               eatline();
               if (newalls < 20 || newalls > newplays) {
                    prfmsg(REROLL5,newplays);
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL6,(newterrs/2));
               outprf(usrnum);
               usrptr->substt=4006;
               break;
          case 4006:
               newcasts=cncint();
               eatline();
               if (newcasts < 20 || (newterrs/2) < newcasts) {
                    prfmsg(REROLL6,(newterrs/2));
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL7,newplays*5);
               outprf(usrnum);
               usrptr->substt=4007;
               break;
          case 4007:
               newarmys=cncint();
               eatline();
               if (newarmys < 20 || (newplays*5) < newarmys) {
                    prfmsg(REROLL7,newplays*5);
                    outprf(usrnum);
                    break;
               }
               prfmsg(REROLL8,newplays);
               outprf(usrnum);
               usrptr->substt=4008;
               break;
          case 4008:
               newcrits=cncint();
               eatline();
               if (newcrits < 20 || newcrits > newplays) {
                    prfmsg(REROLL7,newplays);
                    outprf(usrnum);
                    break;
               }
               prfmsg(SUREBUD,newterrs,newplays,newvills,newbuilt,newalls,newcasts,newarmys,newcrits);
               outprf(usrnum);
               usrptr->substt=4009;
               break;
          case 4009:
               keyin=toupper(cncchr());
               strcpy(vdaptr->prompt,"Command");
               if (regbad) {
                    prfmsg(UNREGYK);
                    usrptr->substt=300;
                    prompt();
                    break;
               }
               if (keyin == 'Y') {
                    prfmsg(OKWEGO);
                    resetnow=1;
                    addnews("*** GAME IS GOING TO RESET ***");
               }
               else {
                    prfmsg(OKNOGO);
               }
               usrptr->substt=300;
               prompt();
               break;
          default:
               break;
          }
     } while (!endcnc());
     rstmbk();
     busy=0;
     return(1);
}

/* Select the next menu and its input state. */
void setmenu(char opt)
{
     char injtxt[6];  /* injected key sequence */
     char clrtxt[6];  /* clear sequence */
     int num;  /* entry number */

     switch (opt) {
     case 42:
          prfmsg(DUMPMEN);
          outprf(usrnum);
          usrptr->substt=906;
          break;
     case 67:
          tglflag(4);
          prf("All chatter is now ");
          if (vdaptr->player->flags&4) {
               prf("ON");
          }
          else {
               prf("OFF");
          }
          prompt();
          break;
     case 77:
          tglflag(2);
          prf("Main chatter is now ");
          if (vdaptr->player->flags&2) {
               prf("ON");
          }
          else {
               prf("OFF");
          }
          prompt();
          break;
     case 80:
          prf("Announce in the news of the realm:\n>");
          outprf(usrnum);
          usrptr->substt=702;
          break;
     case 78:
          prf("\n New Chatter # >");
          usrptr->substt=701;
          outprf(usrnum);
          break;
     case 65:
          if (vdaptr->player->alliance < 1) {
               prfmsg(NOALL);
               prompt();
               break;
          }
          prfmsg(TOOLS2);
          outprf(usrnum);
          usrptr->substt=708;
          break;
     case 86:
          prfmsg(TOOLS1);
          outprf(usrnum);
          usrptr->substt=707;
          break;
     case 49:
          if (gen_haskey(godkey,usrnum,usrptr)) {
               usrptr->substt=2000;
               strcpy(vdaptr->prompt,"Sysop");
               prompt();
               break;
          }
          prompt();
          break;
     case 63:
          strcpy(clrtxt,"OFF");
          strcpy(injtxt,"OFF");
          if (vdaptr->player->flags&2) {
               strcpy(injtxt,"ON");
          }
          if (vdaptr->player->flags&4) {
               strcpy(clrtxt,"ON");
          }
          if (gen_haskey(godkey,usrnum,usrptr)) {
               prf("<1 - Sysop Menu For Order & Chaos>\n");
          }
          prfmsg(SUPMENU,clrtxt,injtxt,vdaptr->player->channel);
          prompt();
          break;
     case 82:
          usrptr->substt=703;
          vdaptr->nextst=700;
          vdaptr->page=0;
          vdaptr->amount=1L;
          memset(&msgrec,0,msgsiz);
          strcpy(&msgrec,"0");
          if (readmsg()) {
               btuinj(usrnum,240);
          }
          else {
               usrptr->substt=700;
               prompt();
          }
          break;
     case 83:
          usrptr->substt=704;
          prf("SEND MESSAGE TO :");
          outprf(usrnum);
          break;
     case 69:
          usrptr->substt=703;
          vdaptr->nextst=700;
          vdaptr->page=64536;
          vdaptr->amount=1L;
          memset(&msgrec,0,msgsiz);
          strcpy(&msgrec,"0");
          if (readmsg()) {
               prfmsg(MSGER);
               outprf(usrnum);
               btuinj(usrnum,240);
          }
          else {
               usrptr->substt=700;
               prfmsg(NOMSGER);
               prompt();
          }
          break;
     case 84:
          begscore();
          prfmsg(HITOP);
          vdaptr->retst=700;
          outprf(usrnum);
          break;
     case 72:
          prfmsg(INSTBAK);
          outprf(usrnum);
          vdaptr->retst=700;
          usrptr->substt=INF3;
          break;
     case 88:
          strcpy(vdaptr->prompt,"Command");
          usrptr->substt=300;
          prompt();
          break;
     default:
          prompt();
          break;
     }
}

/* Handle tavern choices and conversation. */
void tavern(char opt)
{
     switch (opt) {
     case 'X':
          usrptr->substt=500;
          strcpy(vdaptr->prompt,"Village");
          prompt();
          break;
     case 'L':
          prfmsg(RUMORS);
          btuoes(usrnum,1);
          outprf(usrnum);
          usrptr->substt=904;
          vdaptr->newsno=news2->first;
          vdaptr->nextst=550;
          break;
     case 'S':
          prfmsg(SPRUMR);
          outprf(usrnum);
          usrptr->substt=905;
          break;
     case 'O':
          if (vdaptr->newsno > 12) {
               prfmsg(DRUNKYAK);
               vdaptr->newsno=0;
               vdaptr->player->gold=0L;
               i=0;
               j=0;
               while (i < 3 && !j) {
                    k=random(nterrs);
                    terr=ptrblok(terrblk,k);
                    if (terr->village) {
                         vdaptr->player->terr=k;
                         vdaptr->army->terr=k;
                         vdaptr->terr=ptrblok(terrblk,k);
                         updarmy(vdaptr->army->id);
                         updplay(vdaptr->find);
                         if (vdaptr->terr->castle > 0) {
                              vdaptr->castle=ptrblok(castblk,vdaptr->terr->castle);
                         }
                         if (vdaptr->terr->village > 0) {
                              vdaptr->village=ptrblok(villblk,vdaptr->terr->village);
                         }
                         j=1;
                    }
                    else {
                         i++;
                    }
               }
          }
          else {
               prfmsg(MOREALE);
               vdaptr->player->gold-=20L;
               vdaptr->newsno++;
          }
          prompt();
          updplay(vdaptr->player->id);
          vdaptr->newsno++;
          break;
     case 'T':
          cntempty();
          if (vdaptr->empties > 0) {
               prfmsg(PEASYAK);
               outprf(usrnum);
               usrptr->substt=551;
               break;
          }
          else {
               prf("You have no space available to hold them.\n");
               prompt();
          }
          break;
     case 'P':
          i=random(25000);
          if (i > vdaptr->player->gold) {
               prf("He wants some money, what a mooch, eh?\n");
          }
          else {
               vdaptr->player->gold-=(long)i;
               prf("The old fella says....\n");
               oldsay();
          }
          prompt();
          break;
     default:
          bignum(vdaptr->village->peasants);
          prfmsg(TAVMENU,vdaptr->village->name,who);
          prompt();
          break;
     }
}

/* Process a guild selection. */
void guild(char opt)
{
     int num;  /* entry number */

     switch (opt) {
     case 88:
          usrptr->substt=500;
          strcpy(vdaptr->prompt,"Village");
          prompt();
          return;
     case 72:
          total=(vdaptr->player->gold/swrdcost);
          bignum(total);
          prfmsg(SOLDBUY,who);
          usrptr->substt=571;
          break;
     case 66:
          prf("We have no tales to tell yet.\n");
          break;
     case 63:
          prfmsg(GUILDMEN);
          break;
     default:
          prfmsg(GUILDMN2);
     }
     outprf(usrnum);
}

/* Handle equipment purchases. */
void equipmen(char opt)
{
     switch (opt) {
     case 'X':
          usrptr->substt=500;
          strcpy(vdaptr->prompt,"Village");
          prompt();
          return;
     case 'T':
          prfmsg(SCOUYAK);
          outprf(usrnum);
          usrptr->substt=581;
          return;
     case 'P':
          prfmsg(SPYYAK);
          outprf(usrnum);
          usrptr->substt=582;
          return;
     case 'S':
          prfmsg(PLATYAK);
          outprf(usrnum);
          usrptr->substt=583;
          return;
     case 'G':
          prfmsg(GRIFYAK);
          outprf(usrnum);
          usrptr->substt=584;
          return;
     case 'W':
          prfmsg(WAGOYAK);
          outprf(usrnum);
          usrptr->substt=585;
          return;
     case 'I':
          prfmsg(INVIYAK);
          outprf(usrnum);
          usrptr->substt=586;
          return;
     case 'B':
          prfmsg(TRAPYAK);
          outprf(usrnum);
          usrptr->substt=587;
          return;
     default:
          prfmsg(EQULIST,ranks[vdaptr->player->rank]);
          prompt();
     }
}

/* Process alliance business. */
void allymenu(char opt)
{
     switch (opt) {
     case '?':
          prfmsg(ALIANC);
          prompt();
          break;
     case 'X':
          strcpy(vdaptr->prompt,"Command");
          usrptr->substt=300;
          prompt();
          break;
     case 'J':
          if (!vdaptr->player->alliance) {
               prfmsg(WHIALI);
               outprf(usrnum);
               usrptr->substt=402;
          }
          else {
               prfmsg(INALI);
               prompt();
          }
          break;
     case 'Q':
          if (!vdaptr->player->alliance) {
               prfmsg(ALLSP2);
               prompt();
          }
          else {
               prfmsg(ALLSP1);
               outprf(usrnum);
               usrptr->substt=401;
          }
          break;
     case 'D':
          prfmsg(ALLHDR);
          vdaptr->retst=0;
          vdaptr->line=nplays+1;
          usrptr->substt=406;
          btuinj(usrnum,240);
          outprf(usrnum);
          break;
     case 'A':
          prf("Show Alliance Members");
          i=1;
          if (i < nplays) {
               do {
                    play=ptrblok(playblk,i);
                    if (play->alliance == vdaptr->player->alliance && play->alliance > 0) {
                         prf("\n %4d  %30s",play->terr,play->name);
                         outprf(usrnum);
                    }
                    i++;
               } while (i < nplays);
          }
          prompt();
          break;
     case 'L':
          if (vdaptr->player->alliance > 0) {
               prfmsg(ALCAS1);
               outprf(usrnum);
               vdaptr->retst=0;
               usrptr->substt=407;
               btuinj(usrnum,240);
          }
          else {
               prfmsg(NOALL);
               outprf(usrnum);
          }
          break;
     case 'M':
          i=1;
          j=0;
          if (vdaptr->player->alliance < 1) {
               prfmsg(NOALL);
               prompt();
               break;
          }
          while (i < nplays && j < 29) {
               play=ptrblok(playblk,i);
               if (play->alliance == vdaptr->player->alliance) {
                    vdaptr->path2[j]=play->id;
                    j++;
               }
               i++;
          }
          while (j < 30) {
               vdaptr->path2[j]=0;
               j++;
          }
          prf("Send Alliance Message - Press return on a blank line to end.\n");
          outprf(usrnum);
          usrptr->substt=408;
          break;
     case 'C':
          if (vdaptr->player->alliance > 0) {
               prfmsg(INALI);
               prompt();
               break;
          }
          prfmsg(ALICRE);
          outprf(usrnum);
          usrptr->substt=403;
          break;
     case 'P':
          if (vdaptr->player->alliance < 1) {
               prfmsg(NOALL);
               prompt();
               break;
          }
          prfmsg(ALIPWD);
          outprf(usrnum);
          usrptr->substt=404;
          break;
     default:
          prfmsg(HELPYA);
          prompt();
          break;
     }
}

/* Dispatch village actions. */
void villmenu(char opt)
{
     switch (opt) {
     case '?':
          if (vdaptr->terr->castle > 1) {
               prfmsg(VILCSMN);
          }
          else {
               prfmsg(VILMENU);
          }
          prompt();
          break;
     case 'C':
          if (vdaptr->terr->castle < 2) {
               prompt();
               break;
          }
          if (!isowner(vdaptr->castle->owner)) {
               prfmsg(NOTYERS);
               prompt();
               break;
          }
          prfmsg(SELLWHAT);
          outprf(usrnum);
          usrptr->substt=515;
          break;
     case 'X':
          strcpy(vdaptr->prompt,"Command");
          usrptr->substt=300;
          sprintf(tmp,"%s leaves %s.\n",vdaptr->player->name,vdaptr->village->name);
          telterr(vdaptr->player->terr,tmp);
          vdaptr->player->castle=-1;
          prompt();
          break;
     case 'M':
          prfmsg(MARKMENU,vdaptr->village->name);
          vdaptr->item=0;
          asksell();
          break;
     case 'E':
          strcpy(vdaptr->prompt,"Equipment");
          prfmsg(EQULIST,ranks[vdaptr->player->rank]);
          prompt();
          usrptr->substt=580;
          break;
     case 'R':
          if (vdaptr->village->guest > 0) {
               prf("There is no room at the Inn.\n");
               prompt();
               break;
          }
          prfmsg(VILSP3);
          usrptr->substt=592;
          outprf(usrnum);
          break;
     case 'T':
          if (vdaptr->village->peasants < 0L) {
               vdaptr->village->peasants=(-1L*vdaptr->village->peasants);
          }
          strcpy(vdaptr->prompt,"Tavern");
          bignum(vdaptr->village->peasants);
          prfmsg(TAVMENU,vdaptr->village->name,who);
          outprf(usrnum);
          usrptr->substt=550;
          vdaptr->newsno=0;
          break;
     case 'G':
          strcpy(vdaptr->prompt,"Guild");
          prfmsg(GUILDMEN);
          outprf(usrnum);
          usrptr->substt=570;
          break;
     case 'A':
          prfmsg(VILSP2);
          usrptr->substt=502;
          outprf(usrnum);
          break;
     case 'B':
          prfmsg(VILAD2);
          usrptr->substt=593;
          outprf(usrnum);
          break;
     default:
          prfmsg(HELPYA);
          prompt();
     }
}

/* Route commands from the main campaign menu. */
void mainmenu(char opt)
{
     long total;  /* running total */

     badcmd=11;
     switch (opt) {
     case 'Z':
          shostats();
          break;
     case '=':
          prf("Debug dump switched ");
          if (vdaptr->more) {
               prf("on.");
          }
          else {
               prf("off.");
          }
          prompt();
          break;
     case 'J':
          prfmsg(LITTIT);
          outprf(usrnum);
          usrptr->substt=398;
          break;
     case 'R':
          strcpy(vdaptr->prompt,"Settings");
          usrptr->substt=700;
          prompt();
          break;
     case 'M':
          prf("Move to:");
          outprf(usrnum);
          break;
     case 'A':
          begatk();
          break;
     case 'E':
          if (vdaptr->terr->village > 0) {
               strcpy(vdaptr->prompt,"Village");
               usrptr->substt=500;
               entvill();
          }
          else {
               prf("There is no village here to enter!\n");
          }
          prompt();
          break;
     case 'P':
          prompt();
          break;
     case 'C':
          if (vdaptr->terr->castle > 0) {
               if (vdaptr->castle->building > 0 && !vdaptr->castle->newlevel) {
                    prf("You can not enter a castle under construction.\n");
               }
               else {
                    entcast();
               }
          }
          else {
               prf("There is no castle here to enter!\n");
          }
          prompt();
          break;
     case 'B':
          if (!vdaptr->terr->village) {
               prfmsg(VLBLHLP);
               outprf(usrnum);
               usrptr->substt=305;
          }
          else {
               prf(" There is already a village here!");
               prompt();
          }
          break;
     case 'K':
          if (!vdaptr->terr->castle) {
               j=10;
               if (vdaptr->player->gold > 50000L) {
                    for (i=0 ; i < 4 ; i++) {
                         if (vdaptr->army->load[i] < 15) {
                              j=i;
                         }
                    }
                    if (j != 10) {
                         prf("You need at least 15 carts of %s to start building!\n",goods[j]);
                         prompt();
                    }
                    else {
                         j=2;
                         cast=ptrblok(castblk,2);
                         while (!(j >= ncasts) && cast->terr) {
                              j++;
                              cast=ptrblok(castblk,j);
                         }
                         if (j >= ncasts) {
                              break;
                         }
                         vdaptr->castle=ptrblok(castblk,j);
                         usrptr->substt=303;
                         vdaptr->castle->terr=vdaptr->player->terr;
                         vdaptr->castle->owner=vdaptr->find;
                         vdaptr->terr->castle=j;
                         vdaptr->player->gold-=50000L;
                         vdaptr->castle->building=3;
                         vdaptr->castle->newlevel=0;
                         updplay(vdaptr->player->id);
                         updcast(vdaptr->castle->id);
                         for (j=0 ; j < 4 ; j++) {
                              vdaptr->army->load[j]-=15;
                         }
                         updterr(vdaptr->terr->id);
                         updarmy(vdaptr->army->id);
                         prfmsg(BLDCAS1);
                         outprf(usrnum);
                    }
               }
               else {
                    prfmsg(CASNEED);
                    prompt();
               }
          }
          else {
               prf("\33[3;31mThere is already a castle here!\33[0;37m");
               prompt();
          }
          break;
     case 'Y':
          prf("Castles that you own\n");
          begcasls();
          break;
     case 'F':
          if (gather() == 1) {
               total=vdaptr->army->troops;
               if (isowner(vdaptr->terr->owner)) {
                    total+=vdaptr->terr->troops;
               }
               bignum(total);
               prfmsg(LOCSP1,who);
               outprf(usrnum);
               usrptr->substt=301;
          }
          else {
               prompt();
          }
          break;
     case 'W':
          begarmls();
          break;
     case 'L':
          prfmsg(NAMETER);
          outprf(usrnum);
          usrptr->substt=900;
          break;
     case 'I':
          shoinfo();
          prompt();
          break;
     case 'T':
          begforls();
          break;
     case '?':
          setmbk(nthmb);
          prfmsg(MAIN);
          rstmbk();
          prompt();
          break;
     case 'N':
          strcpy(vdaptr->prompt,"Alliance");
          usrptr->substt=400;
          prompt();
          break;
     case 'D':
          begdesc();
          break;
     case 'S':
          if (vdaptr->army->scouts > 0) {
               begscout();
               if (random(100) > 60) {
                    vdaptr->army->scouts--;
                    updarmy(vdaptr->army->id);
               }
          }
          else {
               prfmsg(NOSCOUT);
               prompt();
          }
          break;
     case '\\':
          prf("Say Publicly : ");
          outprf(usrnum);
          usrptr->substt=306;
          break;
     case 47:
          prf("Say To %d : ",vdaptr->player->channel);
          outprf(usrnum);
          usrptr->substt=307;
          break;
     case 'X':
          if (vdaptr->player) {
               vdaptr->player->online=-1;
               vdaptr->player->castle=-1;
               updarmy(vdaptr->army->id);
               updplay(vdaptr->player->id);
               if (vdaptr->player->terr < 11 || vdaptr->player->terr > (nterrs-11)) {
                    prfmsg(NOSQUAT);
               }
          }
          usrptr->substt=LEVEL3;
          pause();
          outprf(usrnum);
          break;
     default:
          if (vdaptr->terr->castle && !isowner(vdaptr->castle->owner) && vdaptr->castle->gravwell != 0) {
               prfmsg(GRAVWEL,vdaptr->castle->name);
          }
          else {
               i=atol(margv[0]);
               if (vdaptr->player->terr == i) {
                    prf("You are already here.");
                    prompt();
                    break;
               }
               if (i > nterrs) {
                    prf("That would be outside of the realm.");
                    prompt();
                    break;
               }
               if (i > 0) {
                    j=0;
                    k=0;
                    do {
                         if (vdaptr->terr->exits[j] == i) {
                              k=1;
                         }
                         j++;
                    } while (j < 8 && !k);
                    if (k > 0) {
                         vdaptr->player->prevterr=vdaptr->player->terr;
                         moveto(i);
                         updplay(vdaptr->player->id);
                         meetforc();
                    }
                    else {
                         vdaptr->i=i;
                         if (vdaptr->army->griffin > 0) {
                              askgrif();
                         }
                         else {
                              begpath();
                         }
                         break;
                    }
               }
               if (!badcmd) {
                    break;
               }
               prfmsg(HELPYA);
          }
          prompt();
     }
     return;
}

/* Begin scouting the surrounding territory. */
void begscout(void)
{
     vdaptr->lstmax=7;
     vdaptr->listing=104;
     vdaptr->homeloc=vdaptr->player->terr;
     for (newterr=0 ; newterr < 10 ; newterr++) {
          vdaptr->trail[newterr]=0;
     }
     for (newterr=0 ; newterr < 8 ; newterr++) {
          vdaptr->trail[newterr+1]=vdaptr->terr->exits[newterr];
          markseen(vdaptr->trail[newterr]);
     }
     nxtscout();
     vdaptr->lstcnt=0;
     btuinj(usrnum,240);
}

/* Continue the scouting report. */
void nxtscout(void)
{
     int step;  /* progress increment */

     for (step=0 ; step < 9 ; step++) {
          vdaptr->trail[step]=vdaptr->trail[step+1];
     }
     if (vdaptr->trail[0] > 0) {
          prf("\n");
          vdaptr->player->terr=vdaptr->trail[0];
          vdaptr->terr=ptrblok(terrblk,vdaptr->trail[0]);
          if (vdaptr->terr->village) {
               vdaptr->village=ptrblok(villblk,vdaptr->terr->village);
          }
          if (vdaptr->terr->castle) {
               vdaptr->castle=ptrblok(castblk,vdaptr->terr->castle);
          }
          vdaptr->lstcnt=-1;
          vdaptr->lstmax=8;
          vdaptr->listing=104;
     }
     else {
          vdaptr->player->terr=vdaptr->homeloc;
          vdaptr->terr=ptrblok(terrblk,vdaptr->homeloc);
          if (vdaptr->terr->village) {
               vdaptr->village=ptrblok(villblk,vdaptr->terr->village);
          }
          if (vdaptr->terr->castle) {
               vdaptr->castle=ptrblok(castblk,vdaptr->terr->castle);
          }
     }
}

/* Move the party into another territory. */
void moveto(int terno)
{
     if (regbad && terno > 500) {
          prfmsg(LAMEYAK);
          vdaptr->lstcnt=vdaptr->lstmax;
          vdaptr->j=vdaptr->depth;
          usrptr->substt=300;
          prompt();
     }
     else if (vdaptr->player->moves < 1) {
          vdaptr->player->moves=0;
          prf("You are out of turns!\n");
     }
     else {
          if (vdaptr->player->moves < 100) {
               vdaptr->player->moves=0;
               prf("You have %d turns left.\n",0);
          }
          if (usrptr->substt != INF2) {
               i=0;
               if (i < nplays) {
                    do {
                         play=ptrblok(playblk,i);
                         if (play->terr == vdaptr->player->terr && vdaptr->player->id != play->id && play->id > -1 && play->userid[0] != 0 && play->online > -1) {
                              othptr=USR(play->online);
                              if (othptr->state == nthstt) {
                                   outprf(usrnum);
                                   prfmsg(JSTLFT,vdaptr->player->name);
                                   othprompt(play->online);
                              }
                         }
                         i++;
                    } while (i < nplays);
               }
          }
          markseen(terno);
          vdaptr->player->moves-=(vdaptr->army->carts/12)+1;
          vdaptr->terr=ptrblok(terrblk,terno);
          vdaptr->player->terr=terno;
          vdaptr->army->terr=terno;
          if (vdaptr->terr->village) {
               vdaptr->village=ptrblok(villblk,vdaptr->terr->village);
          }
          if (vdaptr->terr->castle) {
               vdaptr->castle=ptrblok(castblk,vdaptr->terr->castle);
          }
          if (vdaptr->terr->troops > 0L) {
          }
          if (vdaptr->terr->castle && !isowner(vdaptr->castle->owner) && vdaptr->castle->level > 2 && vdaptr->castle->moat > 0) {
               price=(vdaptr->castle->archers*(vdaptr->castle->moat/100));
               i=0;
               if (price*2 > vdaptr->castle->stores[1]) {
                    price=(vdaptr->castle->stores[1]/2L);
               }
               if (vdaptr->castle->stores[3] < price) {
                    price=vdaptr->castle->stores[3];
               }
               if (price > 0L) {
                    vdaptr->army->troops-=price;
                    vdaptr->castle->stores[3]-=price;
                    vdaptr->castle->stores[1]-=price*2;
                    vdaptr->terr->bodies+=price;
                    updarmy(vdaptr->army->id);
                    updterr(vdaptr->terr->id);
                    updcast(vdaptr->castle->id);
                    prf("\nYour army is hit with a volley of arrows! %s soldiers fall to the ground.",price);
                    sprintf(tmp,"\n\33[1;31m%s has been hit by arrows from castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
                    telowner(vdaptr->castle->owner,tmp);
               }
          }
          i=0;
          if (i < nplays) {
               do {
                    play=ptrblok(playblk,i);
                    if (play->terr == vdaptr->player->terr && vdaptr->player->id != play->id && play->id > -1) {
                         othptr=USR(play->online);
                         if (othptr->state == nthstt && play->userid[0] != 0) {
                              outprf(usrnum);
                              prfmsg(JSTENT,vdaptr->player->name);
                              othprompt(play->online);
                         }
                    }
                    i++;
               } while (i < nplays);
          }
          vdaptr->army->terr=vdaptr->player->terr;
          updarmy(vdaptr->army->id);
          if (!vdaptr->travel) {
               begdesc();
          }
     }
}

/* Prompt for griffin travel. */
void askgrif(void)
{
     prf("Shall we employ the griffin sire (Y/N)? :");
     outprf(usrnum);
     usrptr->substt=320;
}

/* Begin selecting an attack. */
void begatk(void)
{
     vdaptr->retst=0;
     vdaptr->line=0;
     if (vdaptr->player->terr < 11 || vdaptr->player->terr > (nterrs-11)) {
          prfmsg(NOATTAK);
          usrptr->substt=300;
          prompt();
     }
     else {
          i=0;
          if (i < nplays) {
               do {
                    play=ptrblok(playblk,i);
                    if (play->terr == vdaptr->player->terr && vdaptr->player->id != play->id && play->online > -1) {
                         othptr=USR(play->online);
                         if (othptr->state == nthstt) {
                              outprf(usrnum);
                              prf("\n\33[1;5;35mThe troops of %s are entering battle formation.\33[0;1;37m\n",vdaptr->player->name);
                              othprompt(play->online);
                         }
                    }
                    i++;
               } while (i < nplays);
          }
          vdaptr->sel=1;
          play=ptrblok(playblk,1);
          if (play->terr == vdaptr->player->terr && vdaptr->find != play->id && play->castle == -1) {
               prfmsg(ATAKDIS,play->name);
               outprf(usrnum);
               usrptr->substt=309;
          }
          else {
               vdaptr->sel++;
               usrptr->substt=399;
               btuinj(usrnum,240);
          }
     }
}

/* Resolve an attack on another player. */
void atkplay(void)
{
     long sent;  /* delivery status */
     long facing;  /* travel direction */

     play=ptrblok(playblk,vdaptr->sel);
     sent=vdaptr->empties;
     army=ptrblok(armyblk,play->army);
     facing=army->troops;
     fightarm(sent,facing,(long)army->armor);
     army->armor=armleft;
     if (army->troops > 100L) {
          vdaptr->amount=(army->troops-defleft);
          addexper((vdaptr->amount/100L));
          vdaptr->cost=-(play->align/4L);
          addalign(vdaptr->cost);
     }
     vdaptr->army->troops-=sent;
     vdaptr->army->troops-=random(sent/20L);
     if (vdaptr->army->troops < 0L) {
          vdaptr->army->troops=0L;
     }
     army->troops=defleft;
     vdaptr->army->troops+=atkleft;
     bignum(army->troops);
     strcpy(tmp,who);
     bignum(vdaptr->army->troops);
     if (vdaptr->army->troops < 1L) {
          prfmsg(YOUDED);
     }
     else if (army->troops < 1L) {
          prfmsg(DEDHIM,play->name);
     }
     else {
          prf("\nYou have %s troops left my leige, %s has %s troops left!\n",who,play->name,tmp);
     }
     if (play->online > -1) {
          othptr=USR(play->online);
          if (othptr->state == nthstt) {
               outprf(usrnum);
               if (army->troops < 1L) {
                    prfmsg(YOUDED);
               }
               else if (vdaptr->army->troops < 1L) {
                    prfmsg(DEDHIM,vdaptr->player->name);
               }
               else {
                    prf("\nYou have %s troops left my leige, %s has %s troops left!\n",tmp,vdaptr->player->name,who);
               }
               othprompt(play->online);
          }
     }
     vdaptr->terr->bodies+=atklost;
     vdaptr->terr->bodies+=deflost;
     ckdead(play,vdaptr->player);
     updarmy(army->id);
     updarmy(vdaptr->army->id);
     updplay(play->id);
     updplay(vdaptr->player->id);
}

/* Begin the description display. */
void begdesc(void)
{
     vdaptr->lstcnt=0;
     vdaptr->lstmax=9;
     vdaptr->listing=101;
     btuinj(usrnum,240);
}

/* Print the next description line. */
void descline(void)
{
     int way;  /* direction of travel */
     int color;  /* display attribute */
     int found;  /* match indicator */
     int whom;  /* recipient index */
     char side[16];  /* side text */

     color=37;
     way=0;
     found=1;
     switch (vdaptr->lstcnt) {
     case 0:
          prf("\n\33[1;33m");
          strcpy(side,"Void.");
          if (vdaptr->terr->side == 1) {
               color=36;
               strcpy(side,"Order.");
          }
          else if (vdaptr->terr->side == 2) {
               color=31;
               strcpy(side,"Chaos.");
          }
          sprintf(tmp,"\n\33[1;%dm %s \33[1;34m(location %d) : \33[1;%dmClaimed by %s\n",color,vdaptr->terr->name,vdaptr->terr->id,color,side);
          prf(tmp);
          break;
     case 1:
          if (vdaptr->terr->bodies > 0L) {
          }
          break;
     case 2:
          if (!vdaptr->terr->village) {
               break;
          }
          if (vdaptr->village->building > 0) {
               prf("\33[1;34mVillage  : \33[1;33m%s (under construction).\n",vdaptr->village->name);
          }
          else {
               prf("\33[1;34mVillage  : \33[1;33m%s. (",vdaptr->village->name);
               for (k=0 ; k < 4 ; k++) {
                    if (vdaptr->village->price[k] > 0) {
                         prf("B");
                    }
                    else {
                         prf("S");
                    }
               }
               prf(")\n");
          }
          break;
     case 3:
          if (!vdaptr->terr->castle) {
               break;
          }
          j=1;
          if (!isowner(vdaptr->castle->owner) && vdaptr->castle->invis != 0) {
               j=0;
          }
          if (j == 1) {
               if (!vdaptr->castle->newlevel && vdaptr->castle->building > 0) {
                    prf("\33[1;34mCastle   :\33[1;33m %s (under construction).\n",vdaptr->castle->name);
               }
               else {
                    prf("\33[1;34mCastle   :\33[1;33m %s.\n",vdaptr->castle->name);
               }
          }
          else {
               if (random(50) > 45) {
                    prfmsg(SHIMER);
               }
          }
          break;
     case 4:
          if (vdaptr->terr->troops > 0L && vdaptr->terr->owner > 0) {
               strcpy(stance,"toll");
               if (vdaptr->terr->stance == 1) {
                    strcpy(stance,"defensive");
               }
               if (vdaptr->terr->stance == 4) {
                    strcpy(stance,"offensive");
               }
               bignum(vdaptr->terr->troops);
               getowner(vdaptr->terr->owner);
               prfmsg(LOCSP2,who,stance,owner);
          }
          vdaptr->recno=0;
          break;
     case 5:
          play=ptrblok(playblk,nplays-1);
          while (!(found != 1) && vdaptr->recno < (nplays-1)) {
               vdaptr->recno++;
               if (vdaptr->find == vdaptr->recno) {
                    vdaptr->recno++;
               }
               play=ptrblok(playblk,vdaptr->recno);
               if (play->terr == vdaptr->player->terr && vdaptr->find != play->id && play->castle == -1 && play->userid[0] != 0 && play->castle == -1) {
                    army=ptrblok(armyblk,play->army);
                    bignum(army->troops);
                    prfmsg(PLSHOW,play->name,army->name,who);
                    found=0;
               }
          }
          if (vdaptr->recno < (nplays-1)) {
               vdaptr->lstcnt--;
          }
          else {
               vdaptr->recno=-1;
          }
          break;
     case 6:
          army=ptrblok(armyblk,0);
          while (!(army->terr == vdaptr->player->terr) && vdaptr->recno < (narmys-1)) {
               vdaptr->recno++;
               army=ptrblok(armyblk,vdaptr->recno);
               if (army->terr == vdaptr->player->terr && vdaptr->player->army != army->id) {
                    whom=army->owner;
                    if (whom > 1000) {
                         whom-=1000;
                         ally=ptrblok(allyblk,whom);
                         strcpy(tmp,ally->name);
                    }
                    else {
                         play=ptrblok(playblk,vdaptr->terr->owner);
                         strcpy(tmp,play->name);
                    }
                    if (play->army != vdaptr->recno && army->player == -1) {
                         play=ptrblok(playblk,army->player);
                         bignum(army->troops);
                         getowner(army->owner);
                         prfmsg(ARMY1,army->name,who,owner);
                    }
               }
          }
          if (vdaptr->recno < narmys) {
               vdaptr->lstcnt--;
               vdaptr->recno++;
               army=ptrblok(armyblk,vdaptr->recno);
          }
          else {
               vdaptr->recno=-1;
          }
          break;
     case 7:
          crit=ptrblok(critblk,ncrits-1);
          while (!(found != 1) && vdaptr->recno < (ncrits-1)) {
               vdaptr->recno++;
               crit=ptrblok(critblk,vdaptr->recno);
               if (crit->terr == vdaptr->player->terr && crit->name[0] != 0) {
                    bignum(crit->troops);
                    if (vdaptr->recno%2) {
                         strcpy(tmp,"Order");
                    }
                    else {
                         strcpy(tmp,"Chaos");
                    }
                    prfmsg(LOCSP3,crit->name,who,tmp);
                    found=0;
               }
          }
          if (vdaptr->recno < (ncrits-1)) {
               vdaptr->lstcnt--;
          }
          else {
               vdaptr->recno=-1;
          }
          break;
     case 8:
          prf("\33[1;34mExits to : ");
          for (way=0 ; way < 8 ; way++) {
               if (vdaptr->terr->exits[way]) {
                    if (isseen(vdaptr->terr->exits[way])) {
                         prf("\33[1;33m<\33[1;37m%d\33[1;33m> ",vdaptr->terr->exits[way]);
                    }
                    else {
                         prf("\33[0;33m{\33[0;37m%d\33[0;33m} ",vdaptr->terr->exits[way]);
                    }
               }
          }
          prf("\n");
          break;
     }
     return;
}

/* Occasionally show the game announcement at logon. */
int nthlon(void)
{
     setmbk(nthmb);
     if (random(10) < 4) {
          prfmsg(LOGON);
     }
     else if (random(10) < 4) {
          prfmsg(LOGON2);
     }
     else {
          prfmsg(LOGON3);
     }
     outprf(usrnum);
     return(0);
}

/* Close the campaign files at shutdown. */
void nthfin(void)
{
     sprintf(tmp,"Order&Chaos v:%s","1.00.2");
     shocst(tmp,"%s","");
     clsmsg(nthmb);
     clsdata();
     wrnews();
     wrrumors();
}

/* Allocate the in-memory campaign record blocks. */
void alcrecs(void)
{
     terrblk=alcblok(nterrs+10,terrsiz);
     villblk=alcblok(nvills+10,villsiz);
     playblk=alcblok(110,playsiz);
     allyblk=alcblok(nalls+10,allysiz);
     castblk=alcblok(ncasts+10,castsiz);
     armyblk=alcblok(narmys+10,armysiz);
     critblk=alcblok(ncrits+10,critsiz);
}

/* Find the player record for an account. */
int findplay(void)
{
     i=1;
     j=0;
     othacc=uacoff(usrnum);
     while (!(j) && i < nplays) {
          vdaptr->player=ptrblok(playblk,i);
          k=strcmp(vdaptr->player->userid,othacc);
          if (!k) {
               j=1;
          }
          else {
               i++;
          }
     }
     if (j == 1) {
          vdaptr->player=ptrblok(playblk,i);
          vdaptr->army=ptrblok(armyblk,vdaptr->player->army);
          vdaptr->find=vdaptr->player->id;
          prfmsg(GENSP1,vdaptr->player->name);
          return(1);
     }
     else {
          i=1;
          j=0;
          while (!(j) && i < nplays) {
               vdaptr->player=ptrblok(playblk,i);
               if (vdaptr->player->userid[0] == 0) {
                    j=1;
               }
               i++;
          }
          if (j == 1) {
               i=1;
               j=0;
               while (!(i >= narmys) && !j) {
                    vdaptr->army=ptrblok(armyblk,i);
                    if (!vdaptr->army->owner) {
                         j=1;
                    }
                    else {
                         i++;
                    }
               }
               if (i != narmys) {
                    prf("\n");
                    setmbk(nthmb);
                    prfmsg(NEWPLY,othacc);
                    strcpy(vdaptr->player->userid,othacc);
                    vdaptr->find=vdaptr->player->id;
                    vdaptr->player->terr=1;
                    vdaptr->player->online=usrnum;
                    vdaptr->army->owner=vdaptr->find;
                    vdaptr->player->army=vdaptr->army->id;
                    vdaptr->player->name[0]=0;
                    outprf(usrnum);
                    eatline();
                    usrptr->substt=901;
                    return(0);
               }
          }
          prfmsg(GENSP2);
          outprf(usrnum);
          nospace=2;
          return(2);
     }
}

/* Consume the rest of the command line. */
void eatline(void)
{
     cncall();
}

/* Determine the level earned by experience. */
void explevel(int num)
{
     k=0;
     while (!(num <= explvl[k]) && k < 16) {
          k++;
     }
}

/* Print the pause marker. */
void pause(void)
{
     prf("\n[PAUSE]");
}

/* Close the campaign data files. */
void clsdata(void)
{
     FILE *fp;  /* open stream */

     fp=fopen("nthorder.cfg","wb");
     fwrite(&config,confsiz,1,fp);
     fclose(fp);
     clsbtv(terrbb);
     clsbtv(playbb);
     clsbtv(villbb);
     clsbtv(allybb);
     clsbtv(castbb);
     clsbtv(armybb);
     clsbtv(critbb);
     clsbtv(msgbb);
     rstbtv();
}

/* Populate the campaign record blocks from disk. */
void loaddata(void)
{
     config.chaos=0;
     config.order=0;
     config.ordtroops=0L;
     config.chagold=0L;
     config.ordgold=0L;
     config.castles=0;
     config.villages=0;
     setbtv(terrbb);
     for (i=0 ; (nterrs+1) > i ; i++) {
          terr=ptrblok(terrblk,i);
          terr->id=i;
          if (acqbtv(terr,terr,0)) {
               if (terr->side == 1) {
                    config.chaos++;
                    config.chagold+=terr->troops;
               }
               terr->bodies=0L;
               if (terr->side == 2) {
                    config.order++;
                    config.ordgold+=terr->troops;
               }
               config.ordtroops+=terr->troops;
          }
     }
     rstbtv();
     setbtv(playbb);
     i=0;
     if (i < nplays) {
          do {
               play=ptrblok(playblk,i);
               play->id=i;
               play->online=-1;
               if (acqbtv(play,play,0)) {
               }
               i++;
          } while (i < nplays);
     }
     rstbtv();
     setbtv(villbb);
     for (i=0 ; (nvills+1) > i ; i++) {
          vill=ptrblok(villblk,i);
          vill->id=i;
          if (acqbtv(vill,vill,0) && vill->name[0] != 0) {
               config.villages++;
          }
     }
     rstbtv();
     setbtv(allybb);
     i=0;
     if (i < nalls) {
          do {
               ally=ptrblok(allyblk,i);
               ally->id=i;
               if (acqbtv(ally,ally,0)) {
               }
               i++;
          } while (i < nalls);
     }
     rstbtv();
     setbtv(castbb);
     for (i=0 ; (ncasts+1) > i ; i++) {
          cast=ptrblok(castblk,i);
          cast->id=i;
          if (acqbtv(cast,cast,0) && cast->terr > 0) {
               config.castles++;
          }
     }
     rstbtv();
     setbtv(armybb);
     i=0;
     if (i < narmys) {
          do {
               army=ptrblok(armyblk,i);
               army->id=i;
               if (acqbtv(army,army,0)) {
                    army->player=-1;
               }
               i++;
          } while (i < narmys);
     }
     rstbtv();
     setbtv(critbb);
     i=0;
     if (i < ncrits) {
          do {
               crit=ptrblok(critblk,i);
               crit->id=i;
               if (acqbtv(crit,crit,0)) {
                    config.ordtroops+=crit->troops;
                    if (i%2) {
                         config.ordgold+=crit->troops;
                    }
                    else {
                         config.chagold+=crit->troops;
                    }
               }
               i++;
          } while (i < ncrits);
     }
     rstbtv();
     i=0;
     if (i < nalls) {
          do {
               ally=ptrblok(allyblk,i);
               ally->align=0L;
               ally->exper=0L;
               i++;
          } while (i < nalls);
     }
     i=0;
     if (i < nplays) {
          do {
               play=ptrblok(playblk,i);
               if (play->army > 0) {
                    army=ptrblok(armyblk,play->army);
                    army->player=play->id;
               }
               if (play->alliance > 0 || play->alliance < (nalls+1)) {
                    ally=ptrblok(allyblk,play->alliance);
                    ally->align+=play->align;
                    ally->exper+=play->exper;
               }
               i++;
          } while (i < nplays);
     }
}

/* Apply the midnight campaign updates. */
void nthmcu(void)
{
     int recno;  /* record number */
     int changed;  /* record modified flag */
     FILE *fp;  /* open stream */
     long chagold;  /* Chaos gold reserve */
     long ordgold;  /* Order gold reserve */
     int order;  /* Order faction setting */
     int chaos;  /* Chaos faction setting */
     long troops;  /* troop strength */
     char *datstr;  /* formatted date */
     char *timstr;  /* formatted time */

     chagold=0L;
     ordgold=0L;
     order=0;
     chaos=0;
     troops=0L;
     unlink("nth\\nthorder\\NTHORDER.LOG");
     news1->count=0;
     datstr=ncdate(today());
     timstr=nctime(now());
     config.newscnt=news1->count;
     for (recno=0 ; recno < 70 ; recno++) {
          tmp[recno]=196;
          tmp[recno+1]=0;
     }
     addnews(tmp);
     sprintf(tmp,"\33[0;36m--> Order and Chaos Housekeeping \33[37m%s %s \33[36m <--",datstr,timstr);
     addnews(tmp);
     clredges();
     sprintf(tmp,"The `Knifes Edge' is returned to the balance.");
     addnews(tmp);
     sprintf(tmp,"Order&Chaos Cleanup v:%s","1.00.2");
     shocst(tmp,"%s","");
     setmbk(nthmb);
     config.day++;
     for (recno=0 ; recno < ncasts ; recno++) {
          cast=ptrblok(castblk,recno);
          if (cast->building < 0) {
               cast->building=0;
          }
          if (cast->building > 0) {
               cast->building--;
               if (!cast->building) {
                    cast->level=cast->newlevel;
                    if (!cast->level) {
                         sprintf(tmp,"\33[0;36mCastle %s Was Completed.",cast->name);
                         addnews(tmp);
                    }
               }
               else {
                    if (!cast->level) {
                         sprintf(tmp,"\33[0;36mCastle %s construction continues.",cast->name);
                         addnews(tmp);
                    }
               }
               updcast(recno);
          }
          troops+=cast->troops;
          getowner(cast->owner);
          if (isorder) {
               ordgold+=cast->troops;
          }
          if (ischaos) {
               chagold+=cast->troops;
          }
          if (cast->gold > 0L) {
               cast->gold+=cast->gold/100L;
          }
     }
     recno=0;
     if (recno < nvills) {
          do {
               vill=ptrblok(villblk,recno);
               changed=1;
               if (vill->saveday != config.day) {
                    vill->lastvis++;
               }
               if (vill->building > 0) {
                    vill->building--;
                    if (!vill->building) {
                         sprintf(tmp,"Village %s is complete.",vill->name);
                    }
                    else {
                         sprintf(tmp,"Village %s construction continues.",vill->name);
                    }
                    addnews(tmp);
                    changed=1;
               }
               else {
                    vill->lastvis++;
               }
               if (changed) {
                    updvill(recno);
               }
               recno++;
          } while (recno < nvills);
     }
     recno=0;
     if (recno < nterrs) {
          do {
               changed=0;
               terr=ptrblok(terrblk,recno);
               if (terr->bodies > 0L) {
                    terr->bodies-=(terr->bodies*config.rotrate)/100L;
                    if (terr->bodies < 2L) {
                         terr->bodies=0L;
                    }
                    changed=1;
               }
               if (terr->troops > 0L) {
                    getowner(terr->owner);
                    if (ischaos) {
                         chagold+=terr->troops;
                    }
                    else if (isorder) {
                         ordgold+=terr->troops;
                    }
               }
               if (terr->side == 10001) {
                    chaos++;
               }
               if (terr->side == 10002) {
                    order++;
               }
               if (changed) {
                    updterr(recno);
               }
               recno++;
          } while (recno < nterrs);
     }
     recno=0;
     if (recno < nplays) {
          do {
               play=ptrblok(playblk,recno);
               play->online=-1;
               play->deaths=0;
               updplay(recno);
               recno++;
          } while (recno < nplays);
     }
     recno=0;
     if (recno < nalls) {
          do {
               recno++;
          } while (recno < nalls);
     }
     if (resetnow) {
          clsbtv(terrbb);
          clsbtv(playbb);
          clsbtv(villbb);
          clsbtv(allybb);
          clsbtv(castbb);
          clsbtv(armybb);
          clsbtv(critbb);
          clsbtv(newsbb);
          clsbtv(msgbb);
          resetgam();
     }
     else {
          config.ordgold=chagold;
          config.chagold=ordgold;
          config.chaos=order;
          config.order=chaos;
          config.ordtroops=troops;
          shocst("done.","%s","");
          rstmbk();
          fp=fopen("nthorder.cfg","wb");
          fwrite(&config,confsiz,1,fp);
          fclose(fp);
     }
}

/* Send a public message to the game channels. */
void saypub(void)
{
     strcpy(tmp,vdaptr->player->name);
     i=0;
     if (i < nplays) {
          do {
               play=ptrblok(playblk,i);
               if (play->online > -1 && (play->flags&2) && (play->flags&4)) {
                    othptr=USR(play->online);
                    if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                         prf("%s : %s\n",tmp,vdaptr->buf);
                         othprompt(play->online);
                    }
               }
               i++;
          } while (i < nplays);
     }
     usrptr->substt=300;
}

/* Send text to one channel. */
void saychan(void)
{
     strcpy(tmp,vdaptr->player->name);
     i=0;
     if (i < nplays) {
          do {
               play=ptrblok(playblk,i);
#ifdef GCWINNT
               if (play->online > -1) othptr=USR(play->online);
#endif
               if (play->online > -1 && play->channel == vdaptr->player->channel && (play->flags&4) && othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                    prf("%s on channel %d : %s\n",tmp,play->channel,vdaptr->buf);
                    othprompt(play->online);
               }
               i++;
          } while (i < nplays);
     }
     usrptr->substt=300;
}

/* Mark a territory in the player exploration bitmap. */
void markseen(int terno)
{
     int word;  /* current input word */
     int mask;  /* selected status bits */
     int newval;  /* replacement value */

     if (terno >= 1 && terno <= nterrs) {
          word=(terno/16);
          mask=bits[(terno%16)];
          newval=(vdaptr->player->seen[word]|mask);
          vdaptr->player->seen[word]=newval;
          updplay(vdaptr->player->id);
     }
}

/* Finish following the selected route. */
void endpath(void)
{
     if (vdaptr->depth < 900) {
          prf("\nA route has been surveyed: \n");
          usrptr->substt=322;
          outprf(usrnum);
          btuinj(usrnum,240);
     }
     else {
          prf("\nNo path was found.\n");
          usrptr->substt=300;
          prompt();
     }
}

/* Process the remaining steps along a route. */
void pathstps(void)
{
     int step;  /* progress increment */

     step=0;
     j=0;
     while (!(step >= config.ntrail) && !j) {
          pathstep();
          step++;
     }
}

/* Advance one step along the route. */
void pathstep(void)
{
     int moved;  /* movement flag */

     moved=0;
     j=0;
     terr=ptrblok(terrblk,vdaptr->path[vdaptr->j]);
     if (!terr->exits[vdaptr->path3[vdaptr->j]] || vdaptr->path3[vdaptr->j] > 8 || vdaptr->j >= vdaptr->retst || vdaptr->depth < 3) {
          vdaptr->j--;
          if (vdaptr->j < 0) {
               if (vdaptr->depth < 900) {
                    endpath();
                    j=1;
                    return;
               }
               prf("\nNo path was found.\n");
               j=1;
               usrptr->substt=300;
               prompt();
               return;
          }
          vdaptr->path3[vdaptr->j]++;
     }
     terr=ptrblok(terrblk,vdaptr->path[vdaptr->j]);
     if (terr->exits[vdaptr->path3[vdaptr->j]]) {
          if (terr->exits[vdaptr->path3[vdaptr->j]] == vdaptr->i) {
               prf(".");
               outprf(usrnum);
               if (vdaptr->j < vdaptr->depth) {
                    for (i=0 ; (vdaptr->j+1) > i ; i++) {
                         vdaptr->path2[i]=vdaptr->path[i];
                    }
                    vdaptr->path2[vdaptr->j+1]=vdaptr->i;
                    vdaptr->depth=vdaptr->j+1;
                    vdaptr->retst=vdaptr->depth-1;
                    vdaptr->j=vdaptr->retst-1;
               }
          }
          else {
               for (i=0 ; vdaptr->j > i ; i++) {
                    if (vdaptr->path[i] == terr->exits[vdaptr->path3[vdaptr->j]]) {
                         moved=1;
                    }
               }
               if (!moved) {
                    vdaptr->path[vdaptr->j+1]=terr->exits[vdaptr->path3[vdaptr->j]];
                    vdaptr->path3[vdaptr->j+1]=-1;
                    vdaptr->j++;
               }
          }
     }
     vdaptr->path3[vdaptr->j]++;
}

/* Check for opposing forces at the destination. */
void meetforc(void)
{
     int myally;  /* current player alliance */
     char whose[30];  /* owner name */

     if (vdaptr->terr->troops > 0L) {
          myally=vdaptr->player->alliance+1000;
          if (vdaptr->terr->owner != vdaptr->find && vdaptr->terr->owner != myally) {
               badcmd=0;
               sprintf(tmp,"\n\33[0;31m%s has entered %s (%d)!\33[0;1;37m\n",vdaptr->player->name,vdaptr->terr->name,vdaptr->terr->id);
               telowner(vdaptr->terr->owner,tmp);
               if (vdaptr->terr->owner < nplays) {
                    getowner(vdaptr->terr->owner);
                    strcpy(whose,owner);
               }
               else {
                    ally=ptrblok(allyblk,vdaptr->terr->owner-1000);
                    strcpy(whose,ally->name);
               }
               bignum(vdaptr->terr->troops);
               if (vdaptr->terr->stance == 4) {
                    usrptr->substt=312;
                    fight(vdaptr->army->troops,vdaptr->terr->troops);
                    if (vdaptr->terr->troops > 1000L) {
                         vdaptr->amount=(vdaptr->terr->troops-defleft);
                         addexper((vdaptr->amount/1000L));
                         i=vdaptr->terr->owner;
                         if (i > 1000) {
                              i-=1000;
                              ally=ptrblok(allyblk,i);
                              vdaptr->cost=-(ally->align/4L);
                         }
                         else {
                              play=ptrblok(playblk,vdaptr->terr->owner);
                              vdaptr->cost=-(play->align/4L);
                         }
                         addalign(vdaptr->cost);
                    }
                    ckdead(vdaptr->player,0L);
                    prf("\nWe've been ambushed by stationed troops!\n");
                    vdaptr->army->troops=atkleft;
                    vdaptr->terr->troops=defleft;
                    vdaptr->terr->bodies+=atklost;
                    vdaptr->terr->bodies+=deflost;
                    updterr(vdaptr->terr->id);
                    bignum(vdaptr->terr->troops);
                    prf("The resident forces attack you!\n");
                    if (vdaptr->terr->troops) {
                         prf("\nThere are %s troops belonging to %s here.\n",who,whose);
                         prf("(A) attack or (R) retreat? :");
                         outprf(usrnum);
                         usrptr->substt=311;
                    }
                    else {
                         prf("\nYour troops has vanquished this force!\n");
                         usrptr->substt=300;
                         prompt();
                         return;
                    }
               }
               else {
                    prf("\nThere are %s troops belonging to %s here\n",who,whose);
                    if (!vdaptr->terr->stance) {
                         prf("(A) attack, (R) retreat or (T) pay toll ? :");
                    }
                    else {
                         prf("(A) attack or (R) retreat? :");
                    }
                    usrptr->substt=311;
               }
               outprf(usrnum);
          }
     }
}

/* Resolve an engagement with an army. */
void fightarm(long attack,long defend,long armor)
{
     fight(attack,armor);
     armleft=defleft;
     if (!defleft) {
          fight(atkleft,defend);
     }
}

/* Calculate losses for the opposing forces. */
void fight(long attack,long defend)
{
     long attbeg;  /* initial attacking strength */
     long defbeg;  /* initial defending strength */

     attbeg=attack;
     defbeg=defend;
     atkgone=0;
     defgone=0;
     attack-=(long)random((int)attbeg/100);
     if (defend > attack) {
          defend=(defend-attack);
          if (attack < 0L) {
               atkgone=1;
          }
          attack=0L;
          if (attbeg < 30000L) {
               attack+=(long)random((int)(attbeg/100L));
          }
     }
     else {
          attack=(attack-defend);
          if (defbeg < 30000L) {
               defend+=(long)random((int)(defbeg/100L));
          }
          if (defend < 0L) {
               defgone=1;
          }
          defend=0L;
     }
     atkleft=attack;
     defleft=defend;
     atklost=(attbeg-attack);
     deflost=(defbeg-defend);
}

/* Display the castle level and defenses. */
void shocast(void)
{
     prf("Level %d Castle %s.",vdaptr->castle->level,vdaptr->castle->name);
     for (i=0 ; i < 4 ; i++) {
          prf("%s  %d  %d\n",goods[i],vdaptr->castle->workers[i],vdaptr->castle->stores[i]);
     }
     getowner(cast->owner);
     prf("\nOwned by %s\n",owner);
     prompt();
}

/* Begin the nearby territory report. */
void begnear(void)
{
     vdaptr->i=0;
     vdaptr->j=0;
     usrptr->substt=315;
     vdaptr->terr2=ptrblok(terrblk,vdaptr->player->terr);
     for (i=0 ; i < 8 ; i++) {
          for (j=0 ; j < 8 ; j++) {
               vdaptr->nearby[i][j]=0;
          }
     }
     btuinj(usrnum,240);
     prf("Scouting.");
     outprf(usrnum);
}

/* Resume pending work on a host status event. */
void nthsts(void)
{
     int way;  /* direction of travel */
     int pos;  /* position in the file */

     if (status == 5) {
          btuoes(usrnum,0);
          btuinj(usrnum,240);
     }
     else {
          if (status == 240) {
               int idle;  /* inactivity counter */
               int outleft;  /* remaining output */

               idle=1;
               outleft=btuoba(usrnum);
               setmbk(nthmb);
               switch (usrptr->substt) {
               case 300:
                    outprf(usrnum);
                    if (vdaptr->lstcnt < vdaptr->lstmax) {
                         if (vdaptr->listing == 101) {
                              descline();
                         }
                         if (vdaptr->listing == 100) {
                              forline();
                         }
                         if (vdaptr->listing == 102) {
                              armline();
                              idle=0;
                         }
                         if (vdaptr->listing == 103) {
                              casline();
                         }
                         if (vdaptr->listing == 104) {
                              descline();
                              if ((vdaptr->lstcnt+1) == vdaptr->lstmax) {
                                   nxtscout();
                              }
                         }
                         vdaptr->lstcnt++;
                         if (btuoba(usrnum) != outleft) {
                              btuoes(usrnum,1);
                              outprf(usrnum);
                         }
                         else {
                              btuinj(usrnum,240);
                         }
                    }
                    else {
                         prompt();
                    }
                    break;
               case 903:
                    newsline();
                    if (vdaptr->newsno != (news1->count+1)) {
                         vdaptr->newsno++;
                         if (vdaptr->newsno > 500) {
                              vdaptr->newsno=0;
                              btuoes(usrnum,1);
                              outprf(usrnum);
                              break;
                         }
                         btuoes(usrnum,1);
                         outprf(usrnum);
                    }
                    else {
                         pause();
                         outprf(usrnum);
                         usrptr->substt=vdaptr->nextst;
                    }
                    break;
               case 904:
                    rumorlin();
                    if (vdaptr->newsno != news2->count) {
                         vdaptr->newsno++;
                         if (vdaptr->newsno > 500) {
                              vdaptr->newsno=0;
                              btuoes(usrnum,1);
                              outprf(usrnum);
                              break;
                         }
                         btuoes(usrnum,1);
                         outprf(usrnum);
                    }
                    else {
                         outprf(usrnum);
                         usrptr->substt=vdaptr->nextst;
                    }
                    break;
               case 322:
                    vdaptr->sel++;
                    if (vdaptr->sel > vdaptr->depth) {
                         prfmsg(EMBARK);
                         outprf(usrnum);
                         vdaptr->j=1;
                         usrptr->substt=318;
                    }
                    else {
                         i=vdaptr->sel;
                         if (isseen(vdaptr->path2[i])) {
                              if (i > 0) {
                                   if (!isseen(vdaptr->path2[i-1])) {
                                        prf("\33[1;36m");
                                   }
                              }
                              else {
                                   prf("\33[1;36m");
                              }
                              prf("\33[1;33m<\33[1;37m%d\33[1;33m> ",vdaptr->path2[i]);
                         }
                         else {
                              if (i > 0) {
                                   if (isseen(vdaptr->path2[i-1])) {
                                        prf("\33[0;31m");
                                   }
                              }
                              else {
                                   prf("\33[0;31m");
                              }
                              prf("\33[0;33m{\33[0;37m%d\33[0;33m} ",vdaptr->path2[i]);
                         }
                         outprf(usrnum);
                         if (btuoba(usrnum) != outleft) {
                              btuoes(usrnum,1);
                              break;
                         }
                         btuinj(usrnum,240);
                    }
                    break;
               case 314:
                    pathstps();
                    if (vdaptr->sel) {
                         break;
                    }
                    else {
                         btuinj(usrnum,240);
                         break;
                    }
                    break;
               case 317:
                    if (vdaptr->lstcnt == vdaptr->lstmax) {
                         prf("\n");
                         if (vdaptr->j == vdaptr->depth) {
                              usrptr->substt=300;
                              prf("\nYou've arrived.\n");
                              prompt();
                              break;
                         }
                         vdaptr->lstcnt=-1;
                         if (vdaptr->travel == 1) {
                              usrptr->substt=319;
                              prfmsg(CONTIN);
                              outprf(usrnum);
                              break;
                         }
                         vdaptr->j++;
                         if (vdaptr->j < (vdaptr->depth+1)) {
                              moveto(vdaptr->path2[vdaptr->j]);
                         }
                    }
                    else {
                         vdaptr->lstcnt++;
                         prf("\33[s\33[u");
                         descline();
                         outprf(usrnum);
                    }
                    if (btuoba(usrnum) != outleft) {
                         btuoes(usrnum,1);
                    }
                    else {
                         btuinj(usrnum,240);
                    }
                    break;
               case 315:
                    if (vdaptr->terr2->exits[vdaptr->i] > 0) {
                         way=0;
                         prf(".");
                         vdaptr->terr2=ptrblok(terrblk,vdaptr->terr2->exits[vdaptr->i]);
                         while (vdaptr->terr2->exits[way] && way < 8) {
                              vdaptr->nearby[vdaptr->i][way]=vdaptr->terr2->exits[way];
                              way++;
                         }
                         vdaptr->i++;
                    }
                    else {
                         usrptr->substt=313;
                         vdaptr->i=0;
                         prf(".\n");
                    }
                    outprf(usrnum);
                    vdaptr->terr2=ptrblok(terrblk,vdaptr->player->terr);
                    btuinj(usrnum,240);
                    break;
               case 313:
                    if (!vdaptr->i) {
                         pos=0;
                         if (vdaptr->nearby[0][0]) {
                              while (vdaptr->nearby[0][pos]) {
                                   prf(" %d",vdaptr->nearby[0][pos]);
                                   pos++;
                              }
                         }
                    }
                    else {
                         break;
                    }
               case 399:
                    nxtarget();
                    break;
               case 406:
                    vdaptr->line++;
                    if (vdaptr->line > nplays) {
                         vdaptr->line=0;
                         vdaptr->retst++;
                         if (vdaptr->retst > nalls) {
                              usrptr->substt=400;
                              prompt();
                              break;
                         }
                         ally=ptrblok(allyblk,vdaptr->retst);
                         if (ally->name[0] != 0) {
                              prfmsg(ALLLN1,vdaptr->retst,ally->name,ally->exper);
                              outprf(usrnum);
                         }
                         else {
                              vdaptr->line=nplays;
                         }
                    }
                    else {
                         play=ptrblok(playblk,vdaptr->line);
                         if (play->alliance == vdaptr->retst) {
                              prfmsg(ALLLN2,play->name);
                              outprf(usrnum);
                         }
                    }
                    btuinj(usrnum,240);
                    break;
               case 407:
                    vdaptr->retst++;
                    if (vdaptr->retst < (ncasts+1)) {
                         cast=ptrblok(castblk,vdaptr->retst);
                         if (cast->owner == (vdaptr->player->alliance+1000)) {
                              alcasln();
                              btuinj(usrnum,240);
                              break;
                         }
                         btuinj(usrnum,240);
                    }
                    else {
                         usrptr->substt=400;
                         prompt();
                    }
                    break;
               case 703:
                    if (!readmsg()) {
                         break;
                    }
                    else {
                         btuinj(usrnum,240);
                         break;
                    }
                    break;
               case 907:
                    dumpline();
                    if (vdaptr->newsno == 1) {
                         btuinj(usrnum,240);
                    }
                    else {
                         usrptr->substt=906;
                         prfmsg(DUMPMEN);
                         outprf(usrnum);
                    }
                    break;
               case 997:
                    scorelin();
                    break;
               case 2001:
                    break;
               case 3000:
                    drwconf();
                    break;
               case 3002:
                    drwally();
                    break;
               case 3004:
                    drwcast();
                    break;
               case 3007:
                    drwplay();
                    break;
               case 3011:
                    drwarmy();
                    break;
               case 3014:
                    drwvill();
                    break;
               case 3017:
                    drwterr();
                    break;
               case 3020:
                    drwcrit();
                    break;
               default:
                    dfsthn();
                    break;
               }
               rstmbk();
          }
          else {
               dfsthn();
          }
     }
}

/* Draw a numeric progress indication. */
void barnum(int num)
{
     int c;

     for (c=0 ; c < 8 ; c++) {
          numstr[c]=0;
     }
     sprintf(numstr,"%d",num);
     if (numstr[3] == 0) {
          numstr[3]=177;
     }
     if (numstr[2] == 0) {
          numstr[2]=177;
     }
     if (numstr[1] == 0) {
          numstr[1]=177;
     }
     if (numstr[0] == 0) {
          numstr[0]=177;
     }
}

/* Advance the creatures on the world timer. */
void crittick(void)
{
     int way;  /* direction of travel */
     int plyno;  /* player number */
     int wasbusy;  /* previous busy state */
     int oldloc;  /* previous territory */
     int newloc;  /* destination territory */

     wasbusy=busy;
     busy=0;
     setmbk(nthmb);
     upplay++;
     switch (upstep) {
     case 0:
          if (upplay > nplays) {
               upstep++;
               upplay=0;
          }
          else {
               updplay(upplay);
          }
          break;
     case 1:
          if (upplay > nvills) {
               upstep++;
               upplay=0;
          }
          else {
               updvill(upplay);
          }
          break;
     case 2:
          if (upplay > ncasts) {
               upstep=0;
               upplay=0;
          }
          else {
               updcast(upplay);
          }
          break;
     }
     ticks++;
     upcrit++;
     if (upcrit >= ncrits) {
          upcrit=1;
     }
     crit=ptrblok(critblk,upcrit);
     crit->troops+=2L;
     crit->gold+=1L;
     if (crit->terr > nterrs) {
          crit->terr=-1;
     }
     if (crit->terr < 1) {
          crit->terr=random(nterrs)+1;
     }
     terr=ptrblok(terrblk,crit->terr);
     oldloc=crit->terr;
     way=random(8);
     if (terr->exits[way] && terr->exits[way] < (nterrs+1)) {
          terr=ptrblok(terrblk,terr->exits[way]);
          if (critok() && !terr->troops) {
               way=newloc=terr->id;
               crit->terr=newloc;
               crittrn();
               plyno=1;
               if (plyno < nplays) {
                    do {
                         play=ptrblok(playblk,plyno);
                         if (play->terr == way && play->online > -1) {
                              othptr=USR(play->online);
                              if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                                   prfmsg(HICRTTR,crit->name);
                                   othprompt(play->online);
                              }
                         }
                         if (play->terr == oldloc && play->online > -1) {
                              othptr=USR(play->online);
                              if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                                   prfmsg(BYCRTTR,crit->name);
                                   othprompt(play->online);
                              }
                         }
                         plyno++;
                    } while (plyno < nplays);
               }
          }
     }
     if (crit->terr > nterrs || crit->terr < 1) {
          crit->terr=-1;
     }
     else {
          updcrit(crit->id);
     }
}

/* Open the campaign record files. */
void opndata(void)
{
     FILE *fp;  /* open stream */

     fp=fopen("NUM.TXT","wt");
     fprintf(fp,"terr:%d\n",terrsiz);
     fprintf(fp,"pla:%d\n",playsiz);
     fprintf(fp,"vil:%d\n",villsiz);
     fprintf(fp,"arm:%d\n",armysiz);
     fprintf(fp,"cri:%d\n",critsiz);
     fprintf(fp,"cas:%d\n",castsiz);
     villstep=(nvills/180)+1;
     caststep=(ncasts/180)+1;
     playstep=(nplays/180)+1;
     fprintf(fp,"Vil click: %d \n",villstep);
     fprintf(fp,"Cas click: %d \n",villstep);
     fprintf(fp,"Pla click: %d \n",villstep);
     fclose(fp);
     i=0;
     if (i < nplays) {
          do {
               play=ptrblok(playblk,i);
               play->online=-1;
               i++;
          } while (i < nplays);
     }
     rdnews();
     rdrumors();
     makdata();
     terrbb=opnbtv("NTHORTER.DAT",terrsiz);
     playbb=opnbtv("NTHORPLA.DAT",playsiz);
     villbb=opnbtv("NTHORVIL.DAT",villsiz);
     allybb=opnbtv("NTHORALL.DAT",allysiz);
     castbb=opnbtv("NTHORCAS.DAT",castsiz);
     armybb=opnbtv("NTHORARM.DAT",armysiz);
     critbb=opnbtv("NTHORCRI.DAT",critsiz);
     msgbb=opnbtv("NTHORMSG.DAT",msgsiz);
}

/* Write a diagnostic when tracing is enabled. */
void debug(char *text,int num)
{
     char line[80];  /* text buffer */

     if (vdaptr->more && busy) {
          othptr=USR(usrnum);
          if (othptr->state == nthstt) {
               sprintf(line,"(substate = %d) %s - %d\n",usrptr->substt,text,num);
               prf(line);
               outprf(usrnum);
          }
     }
}

#ifndef GCWINNT
/* Select the DOS text display mode. */
void textmode(void)
{
     union REGS regs;  /* DOS interrupt registers */

     regs.h.ah=0;
     regs.h.al=3;
}
#endif

/* Retain the picture filename with the display code disabled. */
void shopic(void)
{
     if (0) prf("NTHOREO.PIC");         /* compiled out; the name stays in the data */
}

/* Display the current character statistics. */
void shostats(void)
{
     char ordtxt[20];  /* Order label */
     char chatxt[20];  /* Chaos label */

     prfmsg(STATS1,"1.00.2",nterrs,config.chaos,config.order);
     bignum(config.ordtroops);
     strcpy(ordtxt,who);
     bignum(config.chagold);
     strcpy(chatxt,who);
     bignum(config.ordgold);
     prfmsg(STATS2,ordtxt,chatxt,who);
     prfmsg(STATS3,ncasts,config.castles);
     prfmsg(STATS4,nvills,config.villages);
     prfmsg(STATS5,nplays,narmys,ncrits);
     prompt();
}

/* Notify other captains of a game event. */
void announce(char *text)
{
     addnews("\33[1;36m%s Pronounces:\33[1;37m");
     addnews(text);
}

/* Toggle the selected status bit. */
void tglflag(int flag)
{
     vdaptr->player->flags^=flag;
}

/* Finish the statistics display. */
void endstats(void)
{

}
