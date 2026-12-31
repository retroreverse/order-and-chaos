/* MAINVAR.H: variables of NTHORDER.C */

extern struct army *army;  /* working army record */
extern struct player *play;  /* working player record */
extern struct terr *terr;  /* territory number */
extern struct castle *cast;  /* working castle record */
extern struct village *vill;  /* working village record */
extern struct alliance *ally;  /* working alliance record */
extern struct critter *crit;  /* creature record */
extern struct config config;  /* game configuration */
extern struct news *news1;  /* working news record */
extern struct news *news2;  /* working news record */
extern struct msgrec msgrec;  /* private message record */
extern int newterrs;  /* new territory record count */
extern int newplays;  /* new player record count */
extern int newvills;  /* new village record count */
extern int newbuilt;  /* new construction count */
extern int newalls;  /* new alliance count */
extern int newcasts;  /* new castle record count */
extern int newarmys;  /* new army record count */
extern int newcrits;  /* new creature record count */
extern struct btvblk *confbb;  /* configuration database handle */
extern struct btvblk *terrbb;  /* territory database handle */
extern struct btvblk *playbb;  /* player database handle */
extern struct btvblk *villbb;  /* village database handle */
extern struct btvblk *allybb;  /* alliance database handle */
extern struct btvblk *castbb;  /* castle database handle */
extern struct btvblk *armybb;  /* army database handle */
extern struct btvblk *critbb;  /* creature database handle */
extern struct btvblk *newsbb;  /* news database handle */
extern struct btvblk *msgbb;  /* message database handle */
extern int nthstt;  /* module state number */
extern char *scrbuf;  /* screen image buffer */
extern int ticks;  /* timer count */
extern int nconfs;  /* number of configuration records */
extern char owner[90];  /* owner identifier */
extern char keyin;  /* last input character */
extern long price;  /* unit price */
extern struct user *othptr;  /* other player session */
extern char numstr[8];  /* formatted number */
extern char who2[20];  /* second player name */
extern char who[30];  /* player identification text */
extern char stance[80];  /* stance text */
extern char *line;  /* text buffer */
extern char regkey[60];  /* registration text */
extern char tmp[300];  /* shared work buffer */
extern char regno[12];  /* registration number */
extern char godkey[15];  /* operator access key */
extern char playkey[15];  /* game access key */
extern int isorder;  /* Order affiliation flag */
extern int ischaos;  /* Chaos affiliation flag */
extern int isneutral;  /* neutral affiliation flag */
extern long total;  /* running total */
extern int i;  /* shared loop index */
extern int j;  /* shared loop index */
extern int k;  /* shared loop index */
extern int m;  /* shared loop index */
extern int exitter;  /* exit territory */
extern int r;  /* shared loop index */
extern int q;  /* shared loop index */
extern int n;  /* shared loop index */
extern int regbad;  /* registration failure flag */
extern char *confptr;  /* configuration buffer */
extern int plysort[200];  /* player ranking order */
extern int allsort[200];  /* alliance ranking order */
extern char *msgstr;  /* message buffer */
extern char *terrblk;  /* storage for territory records */
extern char *villblk;  /* storage for village records */
extern char *playblk;  /* storage for player records */
extern char *allyblk;  /* storage for alliance records */
extern char *castblk;  /* storage for castle records */
extern char *armyblk;  /* storage for army records */
extern char *critblk;  /* storage for creature records */
#ifdef GCWINNT
extern HMCVFILE nthmb;  /* game message catalog */
#else
extern FILE *nthmb;  /* game message catalog */
#endif
extern long atklost;  /* attacker losses */
extern long deflost;  /* defender losses */
extern struct usracc *othacc;  /* other account record */
extern struct vda *othvda;  /* other channel game state */
extern int modnum;  /* module number */
extern int newterr;  /* new territory number */
extern int bowcost;  /* price of a bow */
extern int swrdcost;  /* sword price */
extern int nospace;  /* insufficient room flag */
extern int ncrits;  /* number of creature records */
extern int narmys;  /* number of army records */
extern int ncasts;  /* number of castle records */
extern int nalls;  /* number of alliances */
extern int nvills;  /* number of village records */
extern int nplays;  /* number of player records */
extern int nterrs;  /* number of territory records */
extern int debugon;  /* diagnostics enabled */
extern long defleft;  /* surviving defenders */
extern int defgone;  /* defenders lost */
extern int atkgone;  /* attackers lost */
extern int barcol;  /* progress bar column */
extern int barrow;  /* progress bar row */
extern int lastbar;  /* previous progress bar position */
extern long armleft;  /* army strength remaining */
extern long atkleft;  /* surviving attackers */
extern int busy;  /* operation in progress */
extern int badcmd;  /* invalid command flag */
extern int playstep;  /* player update interval */
extern int caststep;  /* castle update interval */
extern int villstep;  /* village update interval */
extern int playcur;  /* player update cursor */
extern int castcur;  /* castle update cursor */
extern int villcur;  /* village update cursor */
extern int upvillr;  /* village refresh state */
extern int upcrit;  /* creature update flag */
extern int unregd;  /* unregistered flag */
extern int resetday;  /* scheduled reset day */
extern int resetnow;  /* immediate reset flag */
extern int upplay;  /* player update flag */
extern int upstep;  /* update interval */
extern int msgsiz;  /* message record size in bytes */
extern int newssz2;  /* second bulletin size */
extern int newssz1;  /* first bulletin size */
extern int confsiz;  /* configuration record size in bytes */
extern int critsiz;  /* creature record size in bytes */
extern int armysiz;  /* army record size in bytes */
extern int castsiz;  /* castle record size in bytes */
extern int allysiz;  /* alliance record size in bytes */
extern int villsiz;  /* village record size in bytes */
extern int playsiz;  /* player record size in bytes */
extern int terrsiz;  /* territory record size in bytes */
extern char *versnum;  /* numeric game version */
extern char *verstr;  /* printable version */
