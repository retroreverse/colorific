/*
 * RALCLR.C - Colorific v3.0 for The Major BBS 6.2x and Worldgroup (DOS).
 *
 * A global command handler that turns colour and character codes typed by
 * users into ANSI sequences and ASCII characters, in the input line itself.
 * HANDOFF.md records the toolchain and the byte-identical rebuild contract.
 */

#include "gcomm.h"
#include "majorbbs.h"

#include "ralclr.h"                /* message numbers, from RALCLR.MSG     */

#define VERSION  "v3.0"
#define NCODES   255               /* character codes 0-254                */
#define LINBUF  2048              /* size of each work buffer             */
#define OUTMAX   2035              /* stop converting beyond this length   */
#define CLRMAX   251               /* room for text before the final reset */
#define GLBSIZ   50                /* size of the server's globs[] table   */
#define NOCOLOR  -1                /* no colour chosen yet on this line    */
                                   /* indexes of given[] in convert()      */
#define BACK     1                 /*   background colour                  */
#define FORE     2                 /*   foreground colour                  */
#define BLNK     3                 /*   blink                              */
#define NGIVEN   5                 /*   number of entries                  */
#define DISABLED '\b'              /* chkasc(): the sysop disabled it      */
#define NORMAL   "\33[0m"          /* ANSI: all attributes off             */
#define BLINK    "\33[5m"          /* ANSI: blink                          */

void EXPORT init__iltdcolor(void);
void EXPORT reload__ralclr(void);
void loadopts(void);
int  clrlon(void);
int  clrglo(void);
int  convert(int global);
char chkasc(int pos);
int  setclr(int cur,int bright,char *code);
void clrfin(void);
int  chkact(char *actcode,char *regtab);
void glbfirst(int (*rouptr)(void));
char *clrchar(void);
char *clrabrt(void);
char *clrinput(void);
char *asc001(void),*asc002(void),*asc003(void),*asc004(void),*asc005(void);
char *asc006(void),*asc007(void),*asc008(void),*asc009(void),*asc010(void);
char *asc011(void),*asc012(void),*asc013(void),*asc014(void),*asc015(void);
char *asc016(void),*asc017(void),*asc018(void),*asc019(void),*asc020(void);
char *asc021(void),*asc022(void),*asc023(void),*asc024(void),*asc025(void);
char *asc026(void),*asc027(void),*asc028(void),*asc029(void),*asc030(void);
char *asc031(void),*asc032(void),*asc033(void),*asc034(void),*asc035(void);
char *asc036(void),*asc037(void),*asc038(void),*asc039(void),*asc040(void);
char *asc041(void),*asc042(void),*asc043(void),*asc044(void),*asc045(void);
char *asc046(void),*asc047(void),*asc048(void),*asc049(void),*asc050(void);
char *asc051(void),*asc052(void),*asc053(void),*asc054(void),*asc055(void);
char *asc056(void),*asc057(void),*asc058(void),*asc059(void),*asc060(void);
char *asc061(void),*asc062(void),*asc063(void),*asc064(void),*asc065(void);
char *asc066(void),*asc067(void),*asc068(void),*asc069(void),*asc070(void);
char *asc071(void),*asc072(void),*asc073(void),*asc074(void),*asc075(void);
char *asc076(void),*asc077(void),*asc078(void),*asc079(void),*asc080(void);
char *asc081(void),*asc082(void),*asc083(void),*asc084(void),*asc085(void);
char *asc086(void),*asc087(void),*asc088(void),*asc089(void),*asc090(void);
char *asc091(void),*asc092(void),*asc093(void),*asc094(void),*asc095(void);
char *asc096(void),*asc097(void),*asc098(void),*asc099(void),*asc100(void);
char *asc101(void),*asc102(void),*asc103(void),*asc104(void),*asc105(void);
char *asc106(void),*asc107(void),*asc108(void),*asc109(void),*asc110(void);
char *asc111(void),*asc112(void),*asc113(void),*asc114(void),*asc115(void);
char *asc116(void),*asc117(void),*asc118(void),*asc119(void),*asc120(void);
char *asc121(void),*asc122(void),*asc123(void),*asc124(void),*asc125(void);
char *asc126(void),*asc127(void),*asc128(void),*asc129(void),*asc130(void);
char *asc131(void),*asc132(void),*asc133(void),*asc134(void),*asc135(void);
char *asc136(void),*asc137(void),*asc138(void),*asc139(void),*asc140(void);
char *asc141(void),*asc142(void),*asc143(void),*asc144(void),*asc145(void);
char *asc146(void),*asc147(void),*asc148(void),*asc149(void),*asc150(void);
char *asc151(void),*asc152(void),*asc153(void),*asc154(void),*asc155(void);
char *asc156(void),*asc157(void),*asc158(void),*asc159(void),*asc160(void);
char *asc161(void),*asc162(void),*asc163(void),*asc164(void),*asc165(void);
char *asc166(void),*asc167(void),*asc168(void),*asc169(void),*asc170(void);
char *asc171(void),*asc172(void),*asc173(void),*asc174(void),*asc175(void);
char *asc176(void),*asc177(void),*asc178(void),*asc179(void),*asc180(void);
char *asc181(void),*asc182(void),*asc183(void),*asc184(void),*asc185(void);
char *asc186(void),*asc187(void),*asc188(void),*asc189(void),*asc190(void);
char *asc191(void),*asc192(void),*asc193(void),*asc194(void),*asc195(void);
char *asc196(void),*asc197(void),*asc198(void),*asc199(void),*asc200(void);
char *asc201(void),*asc202(void),*asc203(void),*asc204(void),*asc205(void);
char *asc206(void),*asc207(void),*asc208(void),*asc209(void),*asc210(void);
char *asc211(void),*asc212(void),*asc213(void),*asc214(void),*asc215(void);
char *asc216(void),*asc217(void),*asc218(void),*asc219(void),*asc220(void);
char *asc221(void),*asc222(void),*asc223(void),*asc224(void),*asc225(void);
char *asc226(void),*asc227(void),*asc228(void),*asc229(void),*asc230(void);
char *asc231(void),*asc232(void),*asc233(void),*asc234(void),*asc235(void);
char *asc236(void),*asc237(void),*asc238(void),*asc239(void),*asc240(void);
char *asc241(void),*asc242(void),*asc243(void),*asc244(void),*asc245(void);
char *asc246(void),*asc247(void),*asc248(void),*asc249(void),*asc250(void);
char *asc251(void),*asc252(void),*asc253(void),*asc254(void);

struct module ralclr={             /* module interface block               */
     "",                           /*    description for main menu         */
     clrlon,                       /*    user logon supplemental routine   */
     NULL,                         /*    input routine if selected         */
     dfsthn,                       /*    status-input routine if selected  */
     NULL,                         /*    "injoth" routine for this module  */
     NULL,                         /*    user logoff supplemental routine  */
     NULL,                         /*    hangup (lost carrier) routine     */
     NULL,                         /*    midnight cleanup routine          */
     NULL,                         /*    delete-account routine            */
     clrfin                        /*    finish-up (sys shutdown) routine  */
};

int clrstt;                        /* module number                        */
FILE *clrmb;                       /* message file block                   */
char clrkey;                       /* prefix of the commands (CLDKEY)      */
char abrkey;                       /* command to leave a line alone        */
char hlpcmd[4];                    /* "\?"    help                         */
char abrcmd[4];                    /* "\x"    leave this line alone        */
char chrhlp[5];                    /* "\c?"   character help               */
char chrhlp1[5];                   /* "\c??"  character table, first half  */
char chrhlp2[6];                   /* "\c???" character table, second half */
char usekey[16];                   /* key to use the commands (CKEY)       */
char asckey[16];                   /* key to use character codes           */
char blkkey[16];                   /* key to use blinking text             */
char tellblk;                      /* tell users who may not blink? SNBLINK*/
char logonmsg;                     /* show a message at logon? (SHOLGN)    */
int nconv;                         /* characters handled on this line      */
char regstrd;                      /* activation code accepted?            */
char glbdone;                      /* clrglo() installed as a global?      */
char befirst;                      /* install it before the others?        */
int ascok[NCODES];                 /* character codes users may type       */
char *asctxt1;                     /* text of the "\c??" screen            */
char *asctxt2;                     /* text of the "\c???" screen           */
char *savinp;                      /* line without its "\x"                */
char *inpcpy;                      /* line as typed                        */
char *outbuf;                      /* line as converted                    */

/*
 * Initialize the module.
 * Allocate the work buffers, register the text variables, read the options.
 * Original address: 0002:0000.
 */
void EXPORT
init__iltdcolor(void)
{
     stzcpy(ralclr.descrp,gmdnam("RALCLR.MDF"),MNMSIZ);
     clrstt=register_module(&ralclr);
     clrmb=opnmsg("RALCLR.MCV");
     savinp=alczer(LINBUF);
     inpcpy=alczer(LINBUF);
     outbuf=alczer(LINBUF);
     asctxt1=alczer(10);
     asctxt2=alczer(10);
     glbdone=0;
     register_textvar("CLR_CHAR",clrchar);
     register_textvar("CLR_ABRT",clrabrt);
     register_textvar("CLR_INPUT",clrinput);
     register_textvar("CLR_DC001",asc001);
     register_textvar("CLR_DC002",asc002);
     register_textvar("CLR_DC003",asc003);
     register_textvar("CLR_DC004",asc004);
     register_textvar("CLR_DC005",asc005);
     register_textvar("CLR_DC006",asc006);
     register_textvar("CLR_DC007",asc007);
     register_textvar("CLR_DC008",asc008);
     register_textvar("CLR_DC009",asc009);
     register_textvar("CLR_DC010",asc010);
     register_textvar("CLR_DC011",asc011);
     register_textvar("CLR_DC012",asc012);
     register_textvar("CLR_DC013",asc013);
     register_textvar("CLR_DC014",asc014);
     register_textvar("CLR_DC015",asc015);
     register_textvar("CLR_DC016",asc016);
     register_textvar("CLR_DC017",asc017);
     register_textvar("CLR_DC018",asc018);
     register_textvar("CLR_DC019",asc019);
     register_textvar("CLR_DC020",asc020);
     register_textvar("CLR_DC021",asc021);
     register_textvar("CLR_DC022",asc022);
     register_textvar("CLR_DC023",asc023);
     register_textvar("CLR_DC024",asc024);
     register_textvar("CLR_DC025",asc025);
     register_textvar("CLR_DC026",asc026);
     register_textvar("CLR_DC027",asc027);
     register_textvar("CLR_DC028",asc028);
     register_textvar("CLR_DC029",asc029);
     register_textvar("CLR_DC030",asc030);
     register_textvar("CLR_DC031",asc031);
     register_textvar("CLR_DC032",asc032);
     register_textvar("CLR_DC033",asc033);
     register_textvar("CLR_DC034",asc034);
     register_textvar("CLR_DC035",asc035);
     register_textvar("CLR_DC036",asc036);
     register_textvar("CLR_DC037",asc037);
     register_textvar("CLR_DC038",asc038);
     register_textvar("CLR_DC039",asc039);
     register_textvar("CLR_DC040",asc040);
     register_textvar("CLR_DC041",asc041);
     register_textvar("CLR_DC042",asc042);
     register_textvar("CLR_DC043",asc043);
     register_textvar("CLR_DC044",asc044);
     register_textvar("CLR_DC045",asc045);
     register_textvar("CLR_DC046",asc046);
     register_textvar("CLR_DC047",asc047);
     register_textvar("CLR_DC048",asc048);
     register_textvar("CLR_DC049",asc049);
     register_textvar("CLR_DC050",asc050);
     register_textvar("CLR_DC051",asc051);
     register_textvar("CLR_DC052",asc052);
     register_textvar("CLR_DC053",asc053);
     register_textvar("CLR_DC054",asc054);
     register_textvar("CLR_DC055",asc055);
     register_textvar("CLR_DC056",asc056);
     register_textvar("CLR_DC057",asc057);
     register_textvar("CLR_DC058",asc058);
     register_textvar("CLR_DC059",asc059);
     register_textvar("CLR_DC060",asc060);
     register_textvar("CLR_DC061",asc061);
     register_textvar("CLR_DC062",asc062);
     register_textvar("CLR_DC063",asc063);
     register_textvar("CLR_DC064",asc064);
     register_textvar("CLR_DC065",asc065);
     register_textvar("CLR_DC066",asc066);
     register_textvar("CLR_DC067",asc067);
     register_textvar("CLR_DC068",asc068);
     register_textvar("CLR_DC069",asc069);
     register_textvar("CLR_DC070",asc070);
     register_textvar("CLR_DC071",asc071);
     register_textvar("CLR_DC072",asc072);
     register_textvar("CLR_DC073",asc073);
     register_textvar("CLR_DC074",asc074);
     register_textvar("CLR_DC075",asc075);
     register_textvar("CLR_DC076",asc076);
     register_textvar("CLR_DC077",asc077);
     register_textvar("CLR_DC078",asc078);
     register_textvar("CLR_DC079",asc079);
     register_textvar("CLR_DC080",asc080);
     register_textvar("CLR_DC081",asc081);
     register_textvar("CLR_DC082",asc082);
     register_textvar("CLR_DC083",asc083);
     register_textvar("CLR_DC084",asc084);
     register_textvar("CLR_DC085",asc085);
     register_textvar("CLR_DC086",asc086);
     register_textvar("CLR_DC087",asc087);
     register_textvar("CLR_DC088",asc088);
     register_textvar("CLR_DC089",asc089);
     register_textvar("CLR_DC090",asc090);
     register_textvar("CLR_DC091",asc091);
     register_textvar("CLR_DC092",asc092);
     register_textvar("CLR_DC093",asc093);
     register_textvar("CLR_DC094",asc094);
     register_textvar("CLR_DC095",asc095);
     register_textvar("CLR_DC096",asc096);
     register_textvar("CLR_DC097",asc097);
     register_textvar("CLR_DC098",asc098);
     register_textvar("CLR_DC099",asc099);
     register_textvar("CLR_DC100",asc100);
     register_textvar("CLR_DC101",asc101);
     register_textvar("CLR_DC102",asc102);
     register_textvar("CLR_DC103",asc103);
     register_textvar("CLR_DC104",asc104);
     register_textvar("CLR_DC105",asc105);
     register_textvar("CLR_DC106",asc106);
     register_textvar("CLR_DC107",asc107);
     register_textvar("CLR_DC108",asc108);
     register_textvar("CLR_DC109",asc109);
     register_textvar("CLR_DC110",asc110);
     register_textvar("CLR_DC111",asc111);
     register_textvar("CLR_DC112",asc112);
     register_textvar("CLR_DC113",asc113);
     register_textvar("CLR_DC114",asc114);
     register_textvar("CLR_DC115",asc115);
     register_textvar("CLR_DC116",asc116);
     register_textvar("CLR_DC117",asc117);
     register_textvar("CLR_DC118",asc118);
     register_textvar("CLR_DC119",asc119);
     register_textvar("CLR_DC120",asc120);
     register_textvar("CLR_DC121",asc121);
     register_textvar("CLR_DC122",asc122);
     register_textvar("CLR_DC123",asc123);
     register_textvar("CLR_DC124",asc124);
     register_textvar("CLR_DC125",asc125);
     register_textvar("CLR_DC126",asc126);
     register_textvar("CLR_DC127",asc127);
     register_textvar("CLR_DC128",asc128);
     register_textvar("CLR_DC129",asc129);
     register_textvar("CLR_DC130",asc130);
     register_textvar("CLR_DC131",asc131);
     register_textvar("CLR_DC132",asc132);
     register_textvar("CLR_DC133",asc133);
     register_textvar("CLR_DC134",asc134);
     register_textvar("CLR_DC135",asc135);
     register_textvar("CLR_DC136",asc136);
     register_textvar("CLR_DC137",asc137);
     register_textvar("CLR_DC138",asc138);
     register_textvar("CLR_DC139",asc139);
     register_textvar("CLR_DC140",asc140);
     register_textvar("CLR_DC141",asc141);
     register_textvar("CLR_DC142",asc142);
     register_textvar("CLR_DC143",asc143);
     register_textvar("CLR_DC144",asc144);
     register_textvar("CLR_DC145",asc145);
     register_textvar("CLR_DC146",asc146);
     register_textvar("CLR_DC147",asc147);
     register_textvar("CLR_DC148",asc148);
     register_textvar("CLR_DC149",asc149);
     register_textvar("CLR_DC150",asc150);
     register_textvar("CLR_DC151",asc151);
     register_textvar("CLR_DC152",asc152);
     register_textvar("CLR_DC153",asc153);
     register_textvar("CLR_DC154",asc154);
     register_textvar("CLR_DC155",asc155);
     register_textvar("CLR_DC156",asc156);
     register_textvar("CLR_DC157",asc157);
     register_textvar("CLR_DC158",asc158);
     register_textvar("CLR_DC159",asc159);
     register_textvar("CLR_DC160",asc160);
     register_textvar("CLR_DC161",asc161);
     register_textvar("CLR_DC162",asc162);
     register_textvar("CLR_DC163",asc163);
     register_textvar("CLR_DC164",asc164);
     register_textvar("CLR_DC165",asc165);
     register_textvar("CLR_DC166",asc166);
     register_textvar("CLR_DC167",asc167);
     register_textvar("CLR_DC168",asc168);
     register_textvar("CLR_DC169",asc169);
     register_textvar("CLR_DC170",asc170);
     register_textvar("CLR_DC171",asc171);
     register_textvar("CLR_DC172",asc172);
     register_textvar("CLR_DC173",asc173);
     register_textvar("CLR_DC174",asc174);
     register_textvar("CLR_DC175",asc175);
     register_textvar("CLR_DC176",asc176);
     register_textvar("CLR_DC177",asc177);
     register_textvar("CLR_DC178",asc178);
     register_textvar("CLR_DC179",asc179);
     register_textvar("CLR_DC180",asc180);
     register_textvar("CLR_DC181",asc181);
     register_textvar("CLR_DC182",asc182);
     register_textvar("CLR_DC183",asc183);
     register_textvar("CLR_DC184",asc184);
     register_textvar("CLR_DC185",asc185);
     register_textvar("CLR_DC186",asc186);
     register_textvar("CLR_DC187",asc187);
     register_textvar("CLR_DC188",asc188);
     register_textvar("CLR_DC189",asc189);
     register_textvar("CLR_DC190",asc190);
     register_textvar("CLR_DC191",asc191);
     register_textvar("CLR_DC192",asc192);
     register_textvar("CLR_DC193",asc193);
     register_textvar("CLR_DC194",asc194);
     register_textvar("CLR_DC195",asc195);
     register_textvar("CLR_DC196",asc196);
     register_textvar("CLR_DC197",asc197);
     register_textvar("CLR_DC198",asc198);
     register_textvar("CLR_DC199",asc199);
     register_textvar("CLR_DC200",asc200);
     register_textvar("CLR_DC201",asc201);
     register_textvar("CLR_DC202",asc202);
     register_textvar("CLR_DC203",asc203);
     register_textvar("CLR_DC204",asc204);
     register_textvar("CLR_DC205",asc205);
     register_textvar("CLR_DC206",asc206);
     register_textvar("CLR_DC207",asc207);
     register_textvar("CLR_DC208",asc208);
     register_textvar("CLR_DC209",asc209);
     register_textvar("CLR_DC210",asc210);
     register_textvar("CLR_DC211",asc211);
     register_textvar("CLR_DC212",asc212);
     register_textvar("CLR_DC213",asc213);
     register_textvar("CLR_DC214",asc214);
     register_textvar("CLR_DC215",asc215);
     register_textvar("CLR_DC216",asc216);
     register_textvar("CLR_DC217",asc217);
     register_textvar("CLR_DC218",asc218);
     register_textvar("CLR_DC219",asc219);
     register_textvar("CLR_DC220",asc220);
     register_textvar("CLR_DC221",asc221);
     register_textvar("CLR_DC222",asc222);
     register_textvar("CLR_DC223",asc223);
     register_textvar("CLR_DC224",asc224);
     register_textvar("CLR_DC225",asc225);
     register_textvar("CLR_DC226",asc226);
     register_textvar("CLR_DC227",asc227);
     register_textvar("CLR_DC228",asc228);
     register_textvar("CLR_DC229",asc229);
     register_textvar("CLR_DC230",asc230);
     register_textvar("CLR_DC231",asc231);
     register_textvar("CLR_DC232",asc232);
     register_textvar("CLR_DC233",asc233);
     register_textvar("CLR_DC234",asc234);
     register_textvar("CLR_DC235",asc235);
     register_textvar("CLR_DC236",asc236);
     register_textvar("CLR_DC237",asc237);
     register_textvar("CLR_DC238",asc238);
     register_textvar("CLR_DC239",asc239);
     register_textvar("CLR_DC240",asc240);
     register_textvar("CLR_DC241",asc241);
     register_textvar("CLR_DC242",asc242);
     register_textvar("CLR_DC243",asc243);
     register_textvar("CLR_DC244",asc244);
     register_textvar("CLR_DC245",asc245);
     register_textvar("CLR_DC246",asc246);
     register_textvar("CLR_DC247",asc247);
     register_textvar("CLR_DC248",asc248);
     register_textvar("CLR_DC249",asc249);
     register_textvar("CLR_DC250",asc250);
     register_textvar("CLR_DC251",asc251);
     register_textvar("CLR_DC252",asc252);
     register_textvar("CLR_DC253",asc253);
     register_textvar("CLR_DC254",asc254);
     loadopts();
}

/*
 * Read the options again, for the HWS Message File Reloader.
 * Original address: 0002:12B0.
 */
void EXPORT
reload__ralclr(void)
{
     loadopts();
}

/*
 * Read the options, prepare the commands and help texts, check activation.
 * Original address: 0002:12BD.
 */
void
loadopts(void)
{
     int i;

     setmbk(clrmb);
     clrkey=chropt(CLDKEY);
     abrkey=chropt(ABRTKEY);
     tellblk=ynopt(SNBLINK);
     logonmsg=ynopt(SHOLGN);
     befirst=ynopt(LBEFORE);
     strcpy(usekey,stgopt(CKEY));
     strcpy(asckey,stgopt(ASCKEY));
     strcpy(blkkey,stgopt(BLKEY));
     for (i=1 ; i < NCODES ; i++) {
          ascok[i]=ynopt(i+DC001-1);
     }
     ascok[0]=0;
     sprintf(hlpcmd,"%c?",clrkey);
     sprintf(abrcmd,"%c%c",clrkey,abrkey);
     sprintf(chrhlp,"%cc?",clrkey);
     sprintf(chrhlp1,"%cc??",clrkey);
     sprintf(chrhlp2,"%cc???",clrkey);
     free(asctxt1);
     free(asctxt2);
     prfmsg(CDHLP1);
     asctxt1=alczer(strlen(prfbuf)+1);
     strcpy(asctxt1,prfbuf);
     clrprf();
     prfmsg(CDHLP2);
     asctxt2=alczer(strlen(prfbuf)+1);
     strcpy(asctxt2,prfbuf);
     clrprf();
     regstrd=0;
     if (!chkact(stgopt(ACTCOD),   /* digit positions and weights          */
        "\2\1\2\5\5\4\5\10\6\33\0"
        "\2\5\1\1\1\3\5\6\7"
        "\6\5\2\4\1\3\0\23"
        "\4\1\4\7\2\1\7")) {
          shocst("Colorific " VERSION " [DEMO]",
                 "Contact Cheersoft to register.");
     }
     else {
          regstrd=1;
          shocst("Colorific " VERSION " [REG]","Thank you for registering!");
     }
     if (!befirst && !glbdone) {
          globalcmd(clrglo);
          glbdone=1;
     }
}

/*
 * Greet a user who logs on; at the first logon, install the global command.
 * All other modules have installed theirs by then, so ours can go first.
 * Original address: 0002:1513.
 */
int
clrlon(void)
{
     if (regstrd || haskey("MASTER")) {
          if (logonmsg && haskey(usekey)) {
               setmbk(clrmb);
               prfmsg(LGNMSG);
               outprf(usrnum);
          }
          if (!glbdone) {
               glbfirst(clrglo);
               glbdone=1;
          }
     }
     return(0);
}

/*
 * Handle a line of input: show help, obey "\x", or convert the line.
 * Return 1 if the line is used up, 0 to pass it on, -1 if nothing is left.
 * Original address: 0002:1590.
 */
int
clrglo(void)
{
     int i;

     if (margc != 0 && ((regstrd && haskey(usekey)) || haskey("MASTER"))) {
          if (margc == 1) {
               if (sameas(hlpcmd,margv[0])) {
                    setmbk(clrmb);
                    prfmsg(CHLP);
                    outprf(usrnum);
                    return(1);
               }
               if (sameas(chrhlp,margv[0])) {
                    setmbk(clrmb);
                    prfmsg(CDHLP);
                    outprf(usrnum);
                    return(1);
               }
               if (sameas(chrhlp1,margv[0])) {
                    prf(asctxt1);
                    outprf(usrnum);
                    return(1);
               }
               if (sameas(chrhlp2,margv[0])) {
                    prf(asctxt2);
                    outprf(usrnum);
                    return(1);
               }
          }
          if (sameto(abrcmd,margv[0])) {
               rstrin();
               strcpy(savinp,input+2);
               strcpy(input,savinp);
               parsin();
               return(0);
          }
          for (i=0 ; i < margc ; i++) {
               if (strchr(margv[i],clrkey) != NULL) {
                    return(convert(1));
               }
          }
     }
     return(0);
}

/*
 * Convert the codes in a line; global is 1 for the input line, or 0 for the
 * text in inpcpy, with the result in savinp.  Nothing in this module uses 0.
 * Return 0, or -1 if the line had codes only.
 * Original address: 0002:175B.
 */
int
convert(int global)
{
     int told,blinking,hasback,len;
     int given[NGIVEN];            /* codes already given at this position */
     char c;
     int i,attr;

     if (global == 0) {
          setmem(savinp,LINBUF-3,0);
     }
     else {
          rstrin();
          setmem(inpcpy,LINBUF-3,0);
          strcpy(inpcpy,input);
     }
     setmem(outbuf,LINBUF-3,0);
     nconv=0;
     blinking=0;
     len=0;
     told=0;
     hasback=0;
     attr=NOCOLOR;
     given[0]=0;                   /* (sic) never used, nor is the last    */
     given[BACK]=0;
     given[FORE]=0;
     given[BLNK]=0;
     for (i=0 ; i < inplen ; i++) {
          if (inpcpy[i] == clrkey) {
               outbuf[len]='\0';
               i++;
               switch (inpcpy[i]) {
               case 'c':
               case 'C':
                    if (haskey(asckey)) {
                         i++;
                         if ((c=chkasc(i)) != '\0') {
                              i+=2;
                              if (c != DISABLED) {
                                   outbuf[len]=c;
                              }
                              else {
                                   outbuf[len]='\0';
                              }
                              outbuf[len+1]='\0';
                         }
                         else {
                              outbuf[len]=clrkey;
                              outbuf[len+1]=inpcpy[i-1];
                              outbuf[len+2]=inpcpy[i];
                              outbuf[len+3]='\0';
                              i--;
                         }
                         given[BACK]=0;
                         given[FORE]=0;
                         given[BLNK]=0;
                    }
                    else if (chkasc(i) != '\0') {
                         i+=2;
                    }
                    nconv++;
                    break;
               case '0':
                    i++;
                    if (!given[FORE]) {
                         switch (inpcpy[i]) {
                         case '1':
                              attr=setclr(attr,0,"31m");
                              given[FORE]=1;
                              break;
                         case '2':
                              attr=setclr(attr,0,"32m");
                              given[FORE]=1;
                              break;
                         case '3':
                              attr=setclr(attr,0,"33m");
                              given[FORE]=1;
                              break;
                         case '4':
                              attr=setclr(attr,0,"34m");
                              given[FORE]=1;
                              break;
                         case '5':
                              attr=setclr(attr,0,"35m");
                              given[FORE]=1;
                              break;
                         case '6':
                              attr=setclr(attr,0,"36m");
                              given[FORE]=1;
                              break;
                         case '7':
                              attr=setclr(attr,0,"37m");
                              given[FORE]=1;
                              break;
                         case '8':
                              attr=setclr(attr,0,"30m");
                              given[FORE]=1;
                              break;
                         default:
                              outbuf[len]=clrkey;
                              outbuf[len+1]='0';
                              outbuf[len+2]=inpcpy[i];
                              outbuf[len+3]='\0';
                              break;
                         }
                    }
                    break;
               case 'b':
               case 'B':
                    i++;
                    if (!given[BACK]) {
                         switch (inpcpy[i]) {
                         case '1':
                              attr=setclr(attr,attr,"41m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '2':
                              attr=setclr(attr,attr,"42m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '3':
                              attr=setclr(attr,attr,"43m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '4':
                              attr=setclr(attr,attr,"44m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '5':
                              attr=setclr(attr,attr,"45m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '6':
                              attr=setclr(attr,attr,"46m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '7':
                              attr=setclr(attr,attr,"47m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         case '8':
                              attr=setclr(attr,attr,"40m");
                              given[BACK]=1;
                              hasback=1;
                              break;
                         default:
                              outbuf[len]=clrkey;
                              outbuf[len+1]=inpcpy[i-1];
                              outbuf[len+2]=inpcpy[i];
                              outbuf[len+3]='\0';
                              break;
                         }
                    }
                    break;
               case '1':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"31m");
                    }
                    break;
               case '2':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"32m");
                    }
                    break;
               case '3':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"33m");
                    }
                    break;
               case '4':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"34m");
                    }
                    break;
               case '5':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"35m");
                    }
                    break;
               case '6':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"36m");
                    }
                    break;
               case '7':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"37m");
                    }
                    break;
               case '8':
                    if (given[FORE] != 1) {
                         given[FORE]=1;
                         attr=setclr(attr,1,"30m");
                    }
                    break;
               case '9':
                    if (haskey(blkkey)) {
                         if (given[BLNK] != 1) {
                              given[BLNK]=1;
                              if (!blinking) {
                                   strcat(outbuf,BLINK);
                                   blinking=1;
                              }
                              else {
                                   strcat(outbuf,NORMAL);
                                   blinking=0;
                                   attr=0;
                              }
                         }
                    }
                    else if (tellblk && !told) {
                         setmbk(clrmb);
                         told=1;
                         prfmsg(NBLNK);
                         outprf(usrnum);
                         rstmbk();
                    }
                    break;
               default:
                    outbuf[len]=clrkey;
                    outbuf[len+1]='\0';
                    i--;
                    break;
               }
          }
          else {
               given[BACK]=0;
               given[FORE]=0;
               given[BLNK]=0;
               nconv++;
               outbuf[len]=inpcpy[i];
               outbuf[len+1]='\0';
          }
          len=strlen(outbuf);
          if (len > OUTMAX) {
               break;
          }
     }
     if (nconv == 0) {
          return(-1);
     }
     if (strlen(inpcpy) == strlen(outbuf)) {
          if (global) {
               parsin();
          }
          return(0);
     }
     else {
          if ((blinking || hasback) && strlen(outbuf) > CLRMAX && global) {
               stzcpy(inpcpy,outbuf,CLRMAX);
               strcpy(outbuf,inpcpy);
               strcat(outbuf,NORMAL);
          }
          else if (blinking || hasback) {
               strcat(outbuf,NORMAL);
          }
          if (strlen(inpcpy) != strlen(outbuf)) {
               if (global) {
                    setmem(input,INPSIZ-1,0);
                    stzcpy(input,outbuf,INPSIZ-1);
                    parsin();
                    clrprf();
                    return(0);
               }
               else {
                    strcpy(savinp,outbuf);
               }
          }
          if (global) {
               parsin();
          }
          clrprf();
     }
     return(0);
}

/*
 * Read the three-digit character code at a position in the line.
 * Return the character, DISABLED if the sysop does not allow it, or 0.
 * Original address: 0002:1DCB.
 */
char
chkasc(int pos)
{
     char c;
     char digits[4];
     int code;

     digits[0]=inpcpy[pos];
     digits[1]=inpcpy[pos+1];
     digits[2]=inpcpy[pos+2];
     digits[3]='\0';
     if (alldgs(digits)) {
          code=atoi(digits);
          if (code < NCODES && code > 0) {
               c=code;
               if (!ascok[c]) {
                    return(DISABLED);
               }
               return(c);
          }
     }
     return('\0');
}

/*
 * Add a colour sequence to the output; code is its last part, with the "m".
 * Reset or set brightness first if it changes.  Return the new brightness.
 * Original address: 0002:1E52.
 */
int
setclr(int cur,int bright,char *code)
{
     int now;

     if (cur != bright) {
          switch (bright) {
          case 0:
               strcat(outbuf,"\33[0;");
               now=0;
               break;
          case 1:
               strcat(outbuf,"\33[1;");
               now=1;
               break;
          }
     }
     else {
          strcat(outbuf,"\33[");
          now=cur;
     }
     strcat(outbuf,code);
     return(now);
}

/*
 * Close the message file at system shutdown.
 * Original address: 0002:1ED8.
 */
void
clrfin(void)
{
     clsmsg(clrmb);
}

/*
 * Check the activation code against the registration number of the system.
 * regtab holds digit positions and weights; the arithmetic is the vendor's.
 * Original address: 0002:1EF0.
 */
int
chkact(char *actcode,char *regtab)
{
     char code[10];

     code[0]=(bturno[regtab[0]]*bturno[regtab[1]]*regtab[2]
             +bturno[regtab[3]])%26+'A';
     code[1]=(bturno[regtab[4]]*regtab[5]
             +bturno[regtab[6]]*regtab[7]
             +bturno[regtab[8]]*regtab[9])%26+'A';
     code[2]=(bturno[regtab[10]]*regtab[11]
             +bturno[regtab[12]]*bturno[regtab[13]]+regtab[14])%26+'A';
     code[3]=(bturno[regtab[15]]+bturno[regtab[16]]+bturno[regtab[17]]
             +bturno[regtab[18]]*regtab[19])%26+'A';
     code[4]=(bturno[regtab[20]]+bturno[regtab[21]]*regtab[22]
             +bturno[regtab[23]])%26+'A';
     code[5]=(bturno[regtab[24]]*regtab[25]
             +bturno[regtab[26]]+regtab[27])%26+'A';
     code[6]=(bturno[regtab[28]]*bturno[regtab[29]])%26+'A';
     code[7]=(bturno[regtab[30]]
             +bturno[regtab[31]]*bturno[regtab[32]])%26+'A';
     code[8]='\0';
     if (sameas(actcode,code)) {
          return(1);
     }
     return(0);
}

/*
 * Install a global command handler ahead of all the others.
 * Original address: 0002:2235.
 */
void
glbfirst(int (*rouptr)(void))
{
     int i;

     if (nglobs >= GLBSIZ) {
          catastro("TOO MANY GLOBAL COMMAND HANDLERS");
     }
     if (nglobs != 0) {
          for (i=nglobs ; i > 0 ; i--) {
               globs[i]=globs[i-1];
          }
     }
     globs[0]=rouptr;
     nglobs++;
}

/*
 * Text variable CLR_CHAR: the prefix of the commands.
 * Original address: 0002:22C1.
 */
char *
clrchar(void)
{
     return(spr("%c",clrkey));
}

/*
 * Text variable CLR_ABRT: the command to leave a line alone.
 * Original address: 0002:22DB.
 */
char *
clrabrt(void)
{
     return(spr("%c",abrkey));
}

/*
 * Text variables CLR_DC001 to CLR_DC254: one character each, or "N/A" if the
 * sysop does not allow it.
 * Those marked (sic) give another character, or test another code's option.
 * Original addresses: 0002:22F5 to 0002:3DA4, 27 bytes apart.
 */
#define ASCVAR(name,code,text) \
char *name(void) { return(ascok[code] ? text : "N/A"); }

ASCVAR(asc001,1,"\1")
ASCVAR(asc002,2,"\2")
ASCVAR(asc003,3,"\3")
ASCVAR(asc004,4,"\4")
ASCVAR(asc005,5,"\5")
ASCVAR(asc006,6,"\6")
ASCVAR(asc007,7,"\7")
ASCVAR(asc008,8,"\10")
ASCVAR(asc009,9,"\11")
ASCVAR(asc010,10," ")   /* (sic) */
ASCVAR(asc011,11,"\13")
ASCVAR(asc012,12,"\14")
ASCVAR(asc013,13,"\13")   /* (sic) */
ASCVAR(asc014,14,"\16")
ASCVAR(asc015,15,"\17")
ASCVAR(asc016,16,"\20")
ASCVAR(asc017,17,"\21")
ASCVAR(asc018,18,"\22")
ASCVAR(asc019,19,"\23")
ASCVAR(asc020,20,"\24")
ASCVAR(asc021,21,"\25")
ASCVAR(asc022,22,"\26")
ASCVAR(asc023,23,"\27")
ASCVAR(asc024,24,"\30")
ASCVAR(asc025,25,"\31")
ASCVAR(asc026,26,"\26")   /* (sic) */
ASCVAR(asc027,27,"\33")
ASCVAR(asc028,28,"\34")
ASCVAR(asc029,29,"\35")
ASCVAR(asc030,30,"\36")
ASCVAR(asc031,31,"\37")
ASCVAR(asc032,32," ")
ASCVAR(asc033,33,"!")
ASCVAR(asc034,34,"\"")
ASCVAR(asc035,35,"#")
ASCVAR(asc036,36,"$")
ASCVAR(asc037,37,"%")
ASCVAR(asc038,38,"&")
ASCVAR(asc039,39,"'")
ASCVAR(asc040,40,"(")
ASCVAR(asc041,41,")")
ASCVAR(asc042,42,"*")
ASCVAR(asc043,43,"+")
ASCVAR(asc044,44,",")
ASCVAR(asc045,45,"-")
ASCVAR(asc046,46,".")
ASCVAR(asc047,47,"/")
ASCVAR(asc048,8,"0")   /* (sic) */
ASCVAR(asc049,49,"1")
ASCVAR(asc050,50,"2")
ASCVAR(asc051,51,"3")
ASCVAR(asc052,52,"4")
ASCVAR(asc053,53,"5")
ASCVAR(asc054,54,"6")
ASCVAR(asc055,55,"7")
ASCVAR(asc056,56,"8")
ASCVAR(asc057,57,"9")
ASCVAR(asc058,58,":")
ASCVAR(asc059,59,";")
ASCVAR(asc060,60,"<")
ASCVAR(asc061,61,"=")
ASCVAR(asc062,62,">")
ASCVAR(asc063,63,"?")
ASCVAR(asc064,64,"@")
ASCVAR(asc065,65,"A")
ASCVAR(asc066,66,"B")
ASCVAR(asc067,67,"C")
ASCVAR(asc068,68,"D")
ASCVAR(asc069,69,"E")
ASCVAR(asc070,70,"F")
ASCVAR(asc071,71,"G")
ASCVAR(asc072,72,"H")
ASCVAR(asc073,73,"I")
ASCVAR(asc074,74,"J")
ASCVAR(asc075,75,"K")
ASCVAR(asc076,76,"L")
ASCVAR(asc077,77,"M")
ASCVAR(asc078,78,"N")
ASCVAR(asc079,79,"O")
ASCVAR(asc080,80,"P")
ASCVAR(asc081,81,"Q")
ASCVAR(asc082,82,"R")
ASCVAR(asc083,83,"S")
ASCVAR(asc084,84,"T")
ASCVAR(asc085,85,"U")
ASCVAR(asc086,86,"V")
ASCVAR(asc087,87,"W")
ASCVAR(asc088,88,"X")
ASCVAR(asc089,89,"Y")
ASCVAR(asc090,90,"Z")
ASCVAR(asc091,91,"[")
ASCVAR(asc092,92,"\\")
ASCVAR(asc093,93,"]")
ASCVAR(asc094,94,"^")
ASCVAR(asc095,95,"_")
ASCVAR(asc096,96,"`")
ASCVAR(asc097,97,"a")
ASCVAR(asc098,98,"b")
ASCVAR(asc099,99,"c")
ASCVAR(asc100,100,"d")
ASCVAR(asc101,101,"e")
ASCVAR(asc102,102,"f")
ASCVAR(asc103,103,"g")
ASCVAR(asc104,104,"h")
ASCVAR(asc105,105,"i")
ASCVAR(asc106,106,"j")
ASCVAR(asc107,107,"k")
ASCVAR(asc108,108,"l")
ASCVAR(asc109,109,"m")
ASCVAR(asc110,110,"n")
ASCVAR(asc111,111,"o")
ASCVAR(asc112,112,"p")
ASCVAR(asc113,113,"q")
ASCVAR(asc114,114,"r")
ASCVAR(asc115,115,"s")
ASCVAR(asc116,116,"t")
ASCVAR(asc117,117,"u")
ASCVAR(asc118,118,"v")
ASCVAR(asc119,119,"w")
ASCVAR(asc120,120,"x")
ASCVAR(asc121,121,"y")
ASCVAR(asc122,122,"z")
ASCVAR(asc123,123,"{")
ASCVAR(asc124,124,"|")
ASCVAR(asc125,125,"}")
ASCVAR(asc126,126,"~")
ASCVAR(asc127,127,"\177")
ASCVAR(asc128,128,"\200")
ASCVAR(asc129,129,"\201")
ASCVAR(asc130,130,"\202")
ASCVAR(asc131,131,"\203")
ASCVAR(asc132,132,"\204")
ASCVAR(asc133,133,"\205")
ASCVAR(asc134,134,"\206")
ASCVAR(asc135,135,"\207")
ASCVAR(asc136,136,"\210")
ASCVAR(asc137,137,"\211")
ASCVAR(asc138,138,"\212")
ASCVAR(asc139,139,"\213")
ASCVAR(asc140,140,"\214")
ASCVAR(asc141,141,"\216")   /* (sic) */
ASCVAR(asc142,142,"\217")   /* (sic) */
ASCVAR(asc143,143,"\217")
ASCVAR(asc144,144,"\220")
ASCVAR(asc145,145,"\221")
ASCVAR(asc146,146,"\222")
ASCVAR(asc147,147,"\223")
ASCVAR(asc148,148,"\224")
ASCVAR(asc149,149,"\225")
ASCVAR(asc150,150,"\226")
ASCVAR(asc151,151,"\227")
ASCVAR(asc152,152,"\230")
ASCVAR(asc153,153,"\231")
ASCVAR(asc154,154,"\232")
ASCVAR(asc155,155,"\233")
ASCVAR(asc156,156,"\234")
ASCVAR(asc157,157,"\235")
ASCVAR(asc158,158,"\236")
ASCVAR(asc159,159,"\237")
ASCVAR(asc160,160,"\240")
ASCVAR(asc161,161,"\241")
ASCVAR(asc162,162,"\242")
ASCVAR(asc163,163,"\243")
ASCVAR(asc164,164,"\244")
ASCVAR(asc165,165,"\245")
ASCVAR(asc166,166,"\246")
ASCVAR(asc167,167,"\247")
ASCVAR(asc168,168,"\250")
ASCVAR(asc169,169,"\251")
ASCVAR(asc170,170,"\252")
ASCVAR(asc171,171,"\253")
ASCVAR(asc172,172,"\254")
ASCVAR(asc173,173,"\255")
ASCVAR(asc174,174,"\256")
ASCVAR(asc175,175,"\257")
ASCVAR(asc176,176,"\260")
ASCVAR(asc177,177,"\261")
ASCVAR(asc178,178,"\262")
ASCVAR(asc179,179,"\263")
ASCVAR(asc180,180,"\264")
ASCVAR(asc181,181,"\265")
ASCVAR(asc182,182,"\266")
ASCVAR(asc183,183,"\267")
ASCVAR(asc184,184,"\270")
ASCVAR(asc185,185,"\271")
ASCVAR(asc186,186,"\272")
ASCVAR(asc187,187,"\273")
ASCVAR(asc188,188,"\274")
ASCVAR(asc189,189,"\275")
ASCVAR(asc190,190,"\276")
ASCVAR(asc191,191,"\277")
ASCVAR(asc192,192,"\300")
ASCVAR(asc193,193,"\301")
ASCVAR(asc194,194,"\302")
ASCVAR(asc195,195,"\303")
ASCVAR(asc196,196,"\304")
ASCVAR(asc197,197,"\305")
ASCVAR(asc198,198,"\306")
ASCVAR(asc199,199,"\307")
ASCVAR(asc200,200,"\310")
ASCVAR(asc201,201,"\311")
ASCVAR(asc202,202,"\312")
ASCVAR(asc203,203,"\313")
ASCVAR(asc204,204,"\314")
ASCVAR(asc205,205,"\315")
ASCVAR(asc206,206,"\316")
ASCVAR(asc207,207,"\317")
ASCVAR(asc208,208,"\320")
ASCVAR(asc209,209,"\321")
ASCVAR(asc210,210,"\322")
ASCVAR(asc211,211,"\323")
ASCVAR(asc212,212,"\324")
ASCVAR(asc213,213,"\325")
ASCVAR(asc214,214,"\326")
ASCVAR(asc215,215,"\327")
ASCVAR(asc216,216,"\330")
ASCVAR(asc217,217,"\331")
ASCVAR(asc218,218,"\332")
ASCVAR(asc219,219,"\333")
ASCVAR(asc220,220,"\334")
ASCVAR(asc221,221,"\335")
ASCVAR(asc222,222,"\336")
ASCVAR(asc223,223,"\337")
ASCVAR(asc224,224,"\340")
ASCVAR(asc225,225,"\341")
ASCVAR(asc226,226,"\342")
ASCVAR(asc227,227,"\343")
ASCVAR(asc228,228,"\344")
ASCVAR(asc229,229,"\345")
ASCVAR(asc230,230,"\346")
ASCVAR(asc231,231,"\347")
ASCVAR(asc232,232,"\350")
ASCVAR(asc233,233,"\351")
ASCVAR(asc234,234,"\352")
ASCVAR(asc235,235,"\353")
ASCVAR(asc236,236,"\354")
ASCVAR(asc237,237,"\355")
ASCVAR(asc238,238,"\356")
ASCVAR(asc239,239,"\357")
ASCVAR(asc240,240,"\360")
ASCVAR(asc241,241,"\361")
ASCVAR(asc242,242,"\362")
ASCVAR(asc243,243,"\363")
ASCVAR(asc244,244,"\364")
ASCVAR(asc245,245,"\365")
ASCVAR(asc246,246,"\366")
ASCVAR(asc247,247,"\367")
ASCVAR(asc248,248,"\370")
ASCVAR(asc249,249,"\371")
ASCVAR(asc250,250,"\372")
ASCVAR(asc251,251,"\373")
ASCVAR(asc252,252,"\374")
ASCVAR(asc253,253,"\375")
ASCVAR(asc254,254,"\376")

/*
 * Text variable CLR_INPUT: the current input line.
 * Original address: 0002:3DBF.
 */
char *
clrinput(void)
{
     return(input);
}
