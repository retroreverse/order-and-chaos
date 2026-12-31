/* OCTABLES.H: fixed tables; every module has its own copy */

static long explvl[16]={-1,10,100,500,1000,2000,10000,16000,50000L,100000L,200000L,400000L,800000L,1600000L,3200000L,6400000L};  /* experience thresholds by level */
static char ranks[16][20]={  /* titles by experience level */
     "Slave",
     "Knave",
     "Peasant",
     "Serf",
     "Wanderer",
     "Traveller",
     "Adventurer",
     "Knight",
     "Master",
     "Lord",
     "Count",
     "Baron",
     "Duke",
     "Arch Duke",
     "Prince",
     "King"
};
static long alignlvl[30]={-6400000L,-3200000L,-1600000L,-800000L,-400000L,-200000L,-100000L,-50000L,-16000,-10000,-2000,-1000,-500,-100,-1,10,100,500,1000,2000,10000,16000,50000L,100000L,200000L,400000L,800000L,1600000L,3200000L,6400000L};  /* alignment boundaries */
static char aligns[30][16]={  /* titles by alignment */
     "Demonic",
     "Evil",
     "Horror",
     "Venomous",
     "Hostile",
     "Vicious",
     "Malevolent",
     "Fiendish",
     "Diabolical",
     "Corrupt",
     "Mischevious",
     "Cruel",
     "Bane",
     "Scourge",
     "Regular",
     "A Nice",
     "Pleasant",
     "Splendid",
     "Courageous",
     "Reputable",
     "Brave",
     "Honorable",
     "Distinguished",
     "Blameless",
     "Worthy",
     "Ethical",
     "Virtuous",
     "Illustrious",
     "Exalted",
     "Saintly"
};
static char goods[6][20]={  /* commodity names */
     "Grain",
     "Wood",
     "Stone",
     "Iron",
     "Peasants",
     "Poop"
};
static int goodval[6]={10,12,20,30,50,100};  /* base commodity values */
static char conson[20]="bcdfghjklmnpqrstvwxz";  /* consonants for generated names */
static char vowels[6]="aeiouy";  /* vowels for generated names */
static int castcost[7][6]={  /* castle costs by commodity */
     {1000,500,500,800,2,1000},
     {2000,900,700,900,3,2000},
     {3000,1500,1000,1000,8,3000},
     {4000,2500,2000,2000,10,5000},
     {8000,4000,3000,3000,8,6000},
     {10000,5000,4000,6000,12,8000},
     {14000,8000,9000,8000,18,10000}
};
static int villcost[11][6]={  /* village costs by commodity */
     {5,5,5,5,2700,4},
     {15,5,5,5,2900,5},
     {5,15,5,5,2700,4},
     {5,5,15,5,2700,4},
     {5,5,5,15,2900,5},
     {20,20,10,10,4300,7},
     {20,10,20,10,4500,7},
     {20,10,10,20,4500,8},
     {20,20,20,5,3500,6},
     {20,20,5,20,3700,8},
     {20,20,20,20,4800,10}
};
static int villprod[11][4]={  /* village production schedule */
     {-1,-1,-1,-1},
     {1,-1,-1,-1},
     {-1,1,-1,-1},
     {-1,-1,1,-1},
     {-1,-1,-1,1},
     {1,1,-1,-1},
     {1,-1,1,-1},
     {1,-1,-1,1},
     {1,1,1,-1},
     {1,1,-1,1},
     {1,1,1,1}
};
static int guildcst[4]={100,150,300,400};  /* guild prices */
static int bits[16]={1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,-32768};  /* single-bit masks for map words */
static int moonfac[10]={8,2,2,3,3,4,4,4,8,10};  /* modifiers by lunar phase */
static int prodrat[6]={2,4,10,24,40,120};  /* production rates by commodity */
static int peasrat[6]={120,40,24,10,4,2};  /* peasant requirements by commodity */
static int alignfac[10]={0,1,2,3,4,5,4,3,2,1};  /* alignment modifiers */
static int casdays[9]={4,2,4,7,12,12,10,25,30};  /* castle construction times */
static int casneed[8][6]={  /* materials required by castle part */
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10},
     {10,10,10,10,10,10}
};
static char caspart[8][20]={  /* castle component names */
     "Treasury",
     "Garrison",
     "Archers",
     "Moat",
     "Armaments",
     "Daemon Alter",
     "Gravity Alter",
     "Invisibility Alter"
};
static int soldcost=1000;  /* soldier cost */
static char months[12][20]={  /* calendar month names */
     "Jalunus",
     "Februli",
     "Marcsh",
     "Apreil",
     "Maey",
     "Jounus",
     "Juley",
     "Ogaust",
     "Septhembr",
     "Oktobor",
     "Novembre",
     "Descenbin"
};
static char menunam[8][20]={  /* menu titles */
     "Command",
     "Village",
     "Castle",
     "Equiptment",
     "Tavern",
     "Guild",
     "Options",
     "Alliance"
};
static int troopcst[4]={25,75,150,250};  /* troopcst table */
