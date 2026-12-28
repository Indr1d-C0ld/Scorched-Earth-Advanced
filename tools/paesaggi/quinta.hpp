#pragma once
void castello(Canvas& t,int x,int y){
  // Ruderi del castello sopra il promontorio Ovest.
  t.box(x-55,y-13,x+58,y+6,76);
  t.box(x-55,y-13,x-17,y+2,49);
  t.box(x-55,y-14,x-17,y-13,67);
  for(auto [b,h]:{Point{-53,24},{-26,32},{-13,58},{-2,49},{12,31},{33,27},{47,18}}){
    int u=x+b;
    t.box(u,y-h,u+14,y+3,75);
    t.box(u,y-h,u+5,y,65);
    t.line(u-1,y-h-1,u+14,y-h-1,67);
    for(int i=1;i<13;i+=4)t.box(u+i,y-h-3,u+i+1,y-h-1,i<6?67:76);
    t.box(u+2,y-h+3,u+3,y-h+7,93);
    t.box(u+8,y-h+3,u+9,y-h+7,72);
    for(int i=10;i<h-8;i+=9){
      t.box(u+2,y-h+i,u+3,y-h+i+3,93);
      t.box(u+7,y-h+i,u+9,y-h+i+3,73);
    }
    for(int i=0;i<32;i++)t.p(u+rnd(1,11),y-rnd(1,h-1),rnd(0,1)?49:94);
  }
  for(int i=0;i<38;i++)pino(t,x+rnd(-81,75),y+rnd(6,23),rnd(8,28),74,rnd(94,98));
}
void barca(Canvas& t,int x,int y){
  t.line(x-6,y,x+8,y,74);
  t.line(x-4,y+1,x+6,y+1,76);
  t.line(x,y-15,x,y,93);
  t.poly({{x-1,y-14},{x-1,y-2},{x-7,y-2}},106);
  t.poly({{x+1,y-11},{x+1,y-3},{x+6,y-3}},65);
  t.span(x-3,x+20,y+2,125);t.span(x+6,x+15,y+4,124);
}
void quinta(Canvas& t){
  // Sponde e promontori secondari. I colori sono intonati fra loro per non
  // competere con i mezzi sulla linea di gioco.
  const Profile sponda{{0,550},{64,571},{140,625},{237,565},{289,549},{335,565},{390,579},{455,532},
    {509,552},{555,609},{612,638},{683,662},{750,636},{802,630},{862,637},{924,620},{1011,596},
    {1045,589},{1116,608},{1198,644},{1275,652},{1354,619},{1395,597},{1452,523},
    {1490,527},{1570,586},{1618,594},{1659,591},{1707,562},{1791,558},{1893,593},{1920,599}};
  const Profile suolo{{0,688},{160,701},{280,679},{346,670},{470,661},{539,656},{625,646},
    {670,655},{714,677},{846,692},{944,678},{1028,657},{1108,662},{1198,646},
    {1268,660},{1349,647},{1525,669},{1656,665},{1773,670},{1920,654}};
  gen.seed(842);
  for(int x=0;x<W;x++){
    int a=ir(sponda(x)+noise(x/11.,2,69)*3+noise(x/3.,4,78));
    int b=ir(suolo(x)+noise(x/22.,3)*2+noise(x/7.,36)*1.5);
    bool roccia=x<575||x>1385;
    bool forte=x<526||x>1425;
    for(int y=a;y<=b;y++){
      double valle=clamp((y-a)/50.,0.,1.);
      double n=noise(x/46.,y/29.,7)+noise(x/11.,y/22.,81)*.67+noise(x/3.,y/7.,73)*.44;
      bool rupi=roccia&&(x<533||x>1411)&&(y-a)>16&&(b-y)>9&&(n>.61||noise(x/50.,y/13.,47)>.38);
      int c=idx(76+valle*3+n*1.4+(roccia?-2:1),74,82);
      if(rupi)c=idx(46.+noise(x/4.,y/22.,78)*1.4+n*1.6+sample(x,y)*.67,43,50);
      if(y==b)c=121;
      t.p(x,y,c);
    }
    if(x%2&&a+2<b)pino(t,x,a+rnd(1,8),rnd(6,forte?29:19),forte?74:77,forte?94:79);
    if(b>a+20&&x%3==0)pino(t,x,b-rnd(1,9),rnd(8,20),forte?75:78,forte?96:81);
    if(b>a+6&&rnd(0,3)==0){
      int y=rnd(a+4,min(a+13,b));
      int h=forte?rnd(11,28):rnd(6,14);
      pino(t,x,y,h,forte?92:77,forte?rnd(96,101):79);
    }
  }
  borgo(t,799,610,108,751);
  for(int i=0;i<220;i++){
    int x=rnd(1483,1697);int y=rnd(561,595)+ir(sq((x-1598)/96.)*31);
    pino(t,x,y,rnd(11,38),rnd(73,75),rnd(94,99));
  }
  cascina(t,1560,571,32,12,126);cascina(t,1605,568,24,9,127);
  for(int i=0;i<68;i++)pino(t,rnd(1528,1658),rnd(579,599),rnd(11,26),74,rnd(94,99));
  castello(t,300,551);
  for(int x=682;x<930;x++){
    int a=ir(667+sq((x-797)/124.)*17+noise(x/14.,2,30)*1.8);
    int b=ir(687-sq((x-797)/124.)*10+noise(x/21.,2,30));
    for(int y=a;y<=b;y++){int p=t.get(x,y); if(p>=119&&p<=125)t.p(x,y,idx(76+noise(x/6.,y/12.,7)*1.61,74,78));}
    if(b>a){t.p(x,b,119);t.p(x,b+1,121);if(rnd(0,9)==0)t.span(x,x+6,b+2,124);}
  }
  barca(t,419,675);barca(t,1097,675);barca(t,1531,690);
  // Riflessi interrotti sotto gli approdi.
  for(int k=0;k<192;k++){
    int x=rnd(0,W-1);int y=rnd(663,690);
    if(t.get(x,y)!=122&&t.get(x,y)!=123)continue;
    int c=x<536||x>1388?125:124;
    t.span(x,x+rnd(1,11),y,c);
  }
}
