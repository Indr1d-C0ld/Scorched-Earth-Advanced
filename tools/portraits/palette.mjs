// SPDX-License-Identifier: GPL-3.0-only
// Inchiostri dell'interfaccia, da src/frame.cpp e src/frame.hpp.
export const INIZIO=224;
export const COLORI={
 '0':'070b1c','1':'10172e','2':'172942','3':'27405b','4':'476487','5':'7291af','6':'b6cddb','7':'f6faf4',
 b:'372039',t:'693533',o:'915334',p:'bc7337',a:'da9239',g:'f4b94e',f:'ffdb83',i:'fff0c2',
 d:'125559',e:'198b95',x:'46d5ca',w:'acfff2',
 v:'632239',r:'ab3f33',h:'ea5844',z:'ff8c4d',
 c:'3c3348',s:'68586a',k:'99828a',m:'dac6b7',
 R:'f82e1c',G:'ffae19',F:'ffef49',I:'ffffbf'
};
export const tinte=Buffer.from(Object.values(COLORI).join(''),'hex');
