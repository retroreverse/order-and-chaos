/* OCDEFS.H: records and functions of Order & Chaos */

#ifdef GCWINNT
typedef short BTVINT;
#define USR(n) usroff(n)
#ifndef LEVEL3
#define LEVEL3 0
#endif
char *frzseg(void);
#pragma pack(push, 1)
#else
typedef int BTVINT;
#define USR(n) (&user[n])
#endif

struct player {
     BTVINT id;  /* +0x00 record identifier */
     char userid[30];  /* +0x02 BBS account name */
     char name[30];  /* +0x20 display name */
     BTVINT terr;  /* +0x3E territory number */
     long gold;  /* +0x40 gold on hand */
     BTVINT army;  /* +0x44 selected army record */
     BTVINT castle;  /* +0x46 castle identifier */
     long exper;  /* +0x48 experience points */
     long align;  /* +0x4C alignment score */
     BTVINT alliance;  /* +0x50 alliance identifier */
     BTVINT kills;  /* +0x52 opponents defeated */
     BTVINT claimed;  /* +0x54 claim status */
     BTVINT moves;  /* +0x56 moves remaining */
     BTVINT online;  /* +0x58 connected flag */
     BTVINT channel;  /* +0x5A terminal number */
     BTVINT prevterr;  /* +0x5C previous territory */
     BTVINT rank;  /* +0x5E place in the standings */
     BTVINT spare1;  /* +0x60 reserved for record layout */
     BTVINT seen[313];  /* +0x62 bitmap of explored territories */
     BTVINT totdeath;  /* +0x2D4 lifetime death count */
     BTVINT deaths;  /* +0x2D6 death count */
     BTVINT spare2;  /* +0x2D8 reserved for record layout */
     BTVINT flags;  /* +0x2DA status bits */
     BTVINT spare3;  /* +0x2DC reserved for record layout */
     BTVINT alignlv;  /* +0x2DE alignment level */
     char spare4[4];  /* +0x2E0 reserved for record layout */
};
struct terr {
     BTVINT id;  /* +0x00 record identifier */
     BTVINT side;  /* +0x02 controlling faction */
     char name[30];  /* +0x04 display name */
     BTVINT exits[8];  /* +0x22 adjacent territory numbers */
     long troops;  /* +0x32 troop strength */
     BTVINT owner;  /* +0x36 owner identifier */
     BTVINT traps;  /* +0x38 traps set here */
     BTVINT trapper;  /* +0x3A player who set the trap */
     BTVINT claimant;  /* +0x3C player claiming this territory */
     BTVINT stance;  /* +0x3E defensive posture */
     long bodies;  /* +0x40 casualties in this territory */
     BTVINT village;  /* +0x44 village identifier */
     BTVINT castle;  /* +0x46 castle identifier */
     BTVINT lastvis;  /* +0x48 last visitor */
     char spare[6];  /* +0x4A reserved for record layout */
};
struct village {
     BTVINT id;  /* +0x00 record identifier */
     BTVINT terr;  /* +0x02 territory number */
     char name[30];  /* +0x04 display name */
     long gold;  /* +0x22 gold on hand */
     long guards;  /* +0x26 troops on guard */
     char visitor[34];  /* +0x2A visitor text */
     BTVINT spare1;  /* +0x4C reserved for record layout */
     long stock[6];  /* +0x4E quantity of each commodity */
     long maxstk[6];  /* +0x66 capacity by commodity */
     BTVINT price[6];  /* +0x7E unit prices by commodity */
     BTVINT building;  /* +0x8A construction status */
     BTVINT lastvis;  /* +0x8C last visitor */
     char spare2[4];  /* +0x8E reserved for record layout */
     BTVINT guest;  /* +0x92 visiting player */
     long peasants;  /* +0x94 peasant population */
     BTVINT saveday;  /* +0x98 day of last update */
     BTVINT savehour;  /* +0x9A hour of last update */
     char spare3[24];  /* +0x9C reserved for record layout */
};
struct castle {
     BTVINT id;  /* +0x00 record identifier */
     BTVINT terr;  /* +0x02 territory number */
     char name[30];  /* +0x04 display name */
     long stores[6];  /* +0x22 stored commodities */
     BTVINT owner;  /* +0x3A owner identifier */
     long workers[6];  /* +0x3C available workforce */
     long troops;  /* +0x54 troop strength */
     long archers;  /* +0x58 archers on duty */
     BTVINT moat;  /* +0x5C moat defenses */
     BTVINT arms;  /* +0x5E armament stock */
     BTVINT level;  /* +0x60 current level */
     BTVINT newlevel;  /* +0x62 next upgrade level */
     BTVINT building;  /* +0x64 construction status */
     char spare1[4];  /* +0x66 reserved for record layout */
     char gravwell;  /* +0x6A gravity well setting */
     char invis;  /* +0x6B invisibility status */
     long gold;  /* +0x6C gold on hand */
     long plating;  /* +0x70 defensive plating */
     BTVINT saveday;  /* +0x74 day of last update */
     BTVINT savehour;  /* +0x76 hour of last update */
     char spare2[20];  /* +0x78 reserved for record layout */
};
struct army {
     BTVINT id;  /* +0x00 record identifier */
     BTVINT terr;  /* +0x02 territory number */
     char name[30];  /* +0x04 display name */
     BTVINT carts;  /* +0x22 transport capacity */
     BTVINT load[6];  /* +0x24 cargo by commodity */
     BTVINT armor;  /* +0x30 armor rating */
     BTVINT scouts;  /* +0x32 scouting party size */
     BTVINT spies;  /* +0x34 spies available */
     long troops;  /* +0x36 troop strength */
     BTVINT griffin;  /* +0x3A griffin availability */
     BTVINT potions;  /* +0x3C potions carried */
     BTVINT kills;  /* +0x3E opponents defeated */
     BTVINT owner;  /* +0x40 owner identifier */
     BTVINT spare1;  /* +0x42 reserved for record layout */
     BTVINT player;  /* +0x44 player identifier */
     char spare2[10];  /* +0x46 reserved for record layout */
};
struct alliance {
     BTVINT id;  /* +0x00 record identifier */
     char name[30];  /* +0x02 display name */
     char passwd[30];  /* +0x20 access password */
     long exper;  /* +0x3E experience points */
     long align;  /* +0x42 alignment score */
     BTVINT kills;  /* +0x46 opponents defeated */
     BTVINT claimed;  /* +0x48 claim status */
     BTVINT spare1;  /* +0x4A reserved for record layout */
     BTVINT members;  /* +0x4C alliance membership */
     char spare[2];  /* +0x4E reserved for record layout */
};
struct critter {
     BTVINT id;  /* +0x00 record identifier */
     BTVINT terr;  /* +0x02 territory number */
     BTVINT dest;  /* +0x04 destination */
     BTVINT mode;  /* +0x06 behavior mode */
     BTVINT mood;  /* +0x08 creature disposition */
     char name[30];  /* +0x0A display name */
     BTVINT kills;  /* +0x28 opponents defeated */
     long troops;  /* +0x2A troop strength */
     long gold;  /* +0x2E gold on hand */
     BTVINT target;  /* +0x32 selected target */
     char spare[8];  /* +0x34 reserved for record layout */
};
struct news {
     int first;  /* +0x00 first entry index */
     int count;  /* +0x02 number of entries */
     char lines[500][80];  /* +0x04 bulletin text by slot */
};
struct msgrec {
     long num;  /* +0x00 entry number */
     char spare[16];  /* +0x04 reserved for record layout */
     char to[30];  /* +0x14 recipient account */
     char from[30];  /* +0x32 sender account */
     char text[80];  /* +0x50 message text */
};
struct config {
     BTVINT key;  /* +0x00 configuration record key */
     BTVINT rotrate;  /* +0x02 rate of decay */
     BTVINT day;  /* +0x04 game day */
     BTVINT refill;  /* +0x06 replenishment setting */
     BTVINT moonday;  /* +0x08 lunar cycle day */
     BTVINT season;  /* +0x0A current season */
     BTVINT handles;  /* +0x0C alias setting */
     BTVINT crdrate;  /* +0x0E credit rate */
     long ordgold;  /* +0x10 Order gold reserve */
     long chagold;  /* +0x14 Chaos gold reserve */
     long ordtroops;  /* +0x18 Order troop strength */
     BTVINT order;  /* +0x1C Order faction setting */
     BTVINT chaos;  /* +0x1E Chaos faction setting */
     BTVINT econ;  /* +0x20 economy setting */
     long peasants;  /* +0x22 peasant population */
     BTVINT daymoves;  /* +0x26 movement allowance per day */
     BTVINT maxdeath;  /* +0x28 death limit */
     BTVINT maxall;  /* +0x2A alliance limit */
     long msgno;  /* +0x2C message sequence number */
     BTVINT newscnt;  /* +0x30 news item count */
     BTVINT castles;  /* +0x32 castle count */
     BTVINT villages;  /* +0x34 village count */
     BTVINT ntrail;  /* +0x36 trail length */
     BTVINT nterrs;  /* +0x38 number of territory records */
     BTVINT nplays;  /* +0x3A number of player records */
     BTVINT nvills;  /* +0x3C number of village records */
     BTVINT nbuilt;  /* +0x3E number built */
     BTVINT nalls;  /* +0x40 number of alliances */
     BTVINT narmys;  /* +0x42 number of army records */
     BTVINT ncrits;  /* +0x44 number of creature records */
     BTVINT yakterr;  /* +0x46 territory for dialogue */
     BTVINT yaks[8];  /* +0x48 exits from the dialogue territory */
     BTVINT ncasts;  /* +0x58 number of castle records */
     char spare[20];  /* +0x5A reserved for record layout */
};
#ifdef GCWINNT
#pragma pack(pop)
#endif
struct vda {
     char *word;  /* +0x00 current input word */
     struct player *player;  /* +0x04 player record being processed */
     struct terr *terr;  /* +0x08 territory number */
     struct village *village;  /* +0x0C village record for this session */
     struct alliance *alliance;  /* +0x10 alliance record for this session */
     struct castle *castle;  /* +0x14 castle record for this session */
     struct army *army;  /* +0x18 army record for this session */
     struct terr *terr2;  /* +0x1C second territory record */
     struct critter *critter;  /* +0x20 creature identifier */
     int spare1;  /* +0x24 reserved for record layout */
     int nextst;  /* +0x26 next input state */
     char key;  /* +0x28 lookup or input key */
     int more;  /* +0x29 continuation flag */
     char buf[80];  /* +0x2B working buffer */
     int find;  /* +0x7B search state */
     int spare2;  /* +0x7D reserved for record layout */
     int page;  /* +0x7F current page */
     int retst;  /* +0x81 state to resume */
     int line;  /* +0x83 current display line */
     char numbuf[80];  /* +0x85 numeric entry buffer */
     char text[80];  /* +0xD5 message text */
     char prompt[30];  /* +0x125 input prompt */
     int qty;  /* +0x143 quantity requested */
     int onhand;  /* +0x145 quantity available */
     int spare3;  /* +0x147 reserved for record layout */
     long amount;  /* +0x149 quantity requested */
     long cost;  /* +0x14D transaction cost */
     int newsno;  /* +0x151 news entry number */
     char numtxt[20];  /* +0x153 formatted quantity */
     int item;  /* +0x167 selected item */
     int path[40];  /* +0x169 planned route through territories */
     int path2[40];  /* +0x1B9 alternate route */
     int path3[40];  /* +0x209 third route buffer */
     int nearby[8][8];  /* +0x259 nearby territory grid */
     int depth;  /* +0x2D9 search depth */
     int i;  /* +0x2DB saved iteration index */
     int j;  /* +0x2DD saved iteration index */
     int sel;  /* +0x2DF current selection */
     int spare4;  /* +0x2E1 reserved for record layout */
     int spare5;  /* +0x2E3 reserved for record layout */
     int empties;  /* +0x2E5 unoccupied slots */
     int lstcnt;  /* +0x2E7 current listing position */
     int lstmax;  /* +0x2E9 listing limit */
     int recno;  /* +0x2EB record number */
     int listing;  /* +0x2ED active listing mode */
     int homeloc;  /* +0x2EF home territory */
     int trail[10];  /* +0x2F1 recently visited territories */
     int travel;  /* +0x305 travel state */
     int spare6;  /* +0x307 reserved for record layout */
     int price;  /* +0x309 unit price */
     char ansifl;  /* +0x30B ANSI display flag */
     int scnbrk;  /* +0x30C screen break flag */
     struct config *config;  /* +0x30E game configuration */
     struct army *foe;  /* +0x312 army record for this session */
     char syssbk;  /* +0x316 saved system state */
     int echo;  /* +0x317 keyboard echo setting */
};
struct field {
     int row;  /* +0x00 screen row */
     int col;  /* +0x02 screen column */
     void *ptr;  /* +0x04 address of the edited value */
     int type;  /* +0x08 field format */
     long min;  /* +0x0A lowest accepted value */
     long max;  /* +0x0E highest accepted value */
};

#define vdaptr ((struct vda *)vdaptr)
#define othvdap(n) ((struct vda *)vdaoff(n))

void ckfmax(void);
void getconf(void);
void getally(void);
void getcast(void);
void getplay(void);
void getarmy(void);
void dmaok(void);
void getvill(void);
void getterr(void);
void getcrit(void);
void begtrade(void);
void asktrade(void);
void nxtrade(void);
void begbuy(void);
void begsell(void);
void asksell(void);
void askbuy(void);
void nxtsell(void);
void calcost(void);
void begpath(void);
void begcasls(void);
int isowner(int who);
void casline(void);
void begarmls(void);
void armline(void);
void begforls(void);
void forline(void);
void oldsay(void);
void babysay(void);
void chatsay(void);
void buffsay(void);
void hairsay(void);
void bignum(long num);
void prompt(void);
void othprompt(int chan);
int cknum(int kind,char *str);
void sortall(void);
void begscore(void);
void dumpline(void);
void entvill(void);
void setsell(void);
void setbuy(void);
void upoffer(void);
void dnoffer(void);
void bldvill(void);
void sysmenu();
void begnone(int num);
void savnone(int num);
void begconf(void);
void drwconf(void);
void inpconf(void);
void begally(void);
void drwally(void);
void inpally(void);
void savally(void);
void begcast(void);
void drwcast(void);
void inpcast(void);
void savcast(void);
void begplay(void);
void drwplay(void);
void inpplay(void);
void savplay(void);
void begarmy(void);
void drwarmy(void);
void inparmy(void);
void savarmy(void);
void begvill(void);
void drwvill(void);
void inpvill(void);
void savvill(void);
void begterr(void);
void drwterr(void);
void inpterr(void);
void savterr(void);
void begcrit(void);
void drwcrit(void);
void inpcrit(void);
void savcrit(void);
int inrange(long lo,long hi);
void drwfld(int plain,int col,int row,int type);
void gotorc(int row,int col);
void updterr(int recno);
void updplay(int recno);
void updvill(int recno);
void updally(int recno);
void updcast(int recno);
void updarmy(int recno);
void updcrit(int recno);
void updnone(int num);
void telowner(int who,char *text);
void telterr(int terno,char *text);
int badrange(int num,int lo,int hi);
void addexper(long amt);
void addalign(long amt);
void entcast(void);
void chgcast(void);
int gather(void);
int ckdead(struct player *loser,struct player *winner);
void makdata(void);
void eatinp(void);
void progbar(int done,int total,int row,char *ch);
int getrank(long exper);
int getalin(long align);
void sendmsg(char *to,char *from,char *text);
int readmsg(void);
int lastmsg(void);
void readnone(void);
void alcasln(void);
void griffin(void);
void buyoffer(void);
void seloffer(void);
void casoffer(void);
void upgcast(void);
void randname(void);
void crittrn(void);
int critok(void);
void atkcrit(void);
void critwin(long amt);
void casmenu(char opt);
void catchup(void);
void getowner(int who);
void atkarmy(void);
void nxtarget(void);
void makterrs(void);
void makexits(void);
int shortest(int from,int to,int mode);
void askreset(void);
void resetgam(void);
void dupexits(void);
void scrlup(void);
void scrldn(void);
void waste(int num);
void drwbox(int boxno);
void clstown(void);
void opntown(void);
void gettown(void);
void nxttown(void);
void chkaddr(void);
int numonly(char *str);
void shohost(void);
void chkreg(void);
void cntyaks(void);
int noexit(int terno,struct terr *tptr);
void makcasts(void);
void makvills(void);
void clredges(void);
void clrpath(void);
void telloser(int who,char *text);
void scorelin(void);
void newgame(void);
void shoinfo(void);
void telplays(char *text);
void cntempty(void);
void chkreg2(void);
int isseen(int terno);
void addnews(char *text);
void rdnews(void);
void wrnews(void);
void newsline(void);
void addrumor(char *text);
void rdrumors(void);
void wrrumors(void);
void rumorlin(void);
void hrvills(void);
void hrcasts(void);
void hrplays(void);
#ifdef GCWINNT
void init__nthorder(void);
#else
void EXPORT INIT__NTHORDER(void);
#endif
void initconf(void);
void nthhup(void);
void oldprompt(void);
int nthinp(void);
void setmenu(char opt);
void tavern(char opt);
void guild(char opt);
void equipmen(char opt);
void allymenu(char opt);
void villmenu(char opt);
void mainmenu(char opt);
void begscout(void);
void nxtscout(void);
void moveto(int terno);
void askgrif(void);
void begatk(void);
void atkplay(void);
void begdesc(void);
void descline(void);
int nthlon(void);
void nthfin(void);
void alcrecs(void);
int findplay(void);
void eatline(void);
void explevel(int num);
void pause(void);
void clsdata(void);
void loaddata(void);
void nthmcu(void);
void saypub(void);
void saychan(void);
void markseen(int terno);
void endpath(void);
void pathstps(void);
void pathstep(void);
void meetforc(void);
void fightarm(long attack,long defend,long armor);
void fight(long attack,long defend);
void shocast(void);
void begnear(void);
void nthsts(void);
void barnum(int num);
void crittick(void);
void opndata(void);
void debug(char *text,int num);
#ifndef GCWINNT
void textmode(void);
#endif
void shopic(void);
void shostats(void);
void announce(char *text);
void tglflag(int flag);
void endstats(void);
