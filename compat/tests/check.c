#include <string.h>
#include <assert.h>
#include "display.c"
static int width,height;
static unsigned limit;
static _Bool locked;
int *wref(void){return &width;} int *href(void){return &height;}
unsigned *rref(void){return &limit;} _Bool *lref(void){return &locked;}
void *dlopen(const char*name,int flags){return (void*)name;}
void *dlsym(void *lib, const char*name){
if(strstr(name,"width"))return wref;
if(strstr(name,"height"))return href;
if(strstr(name,"limit"))return rref;
if(strstr(name,"lock"))return lref;
return 0;}
int main(void){
int caps[]={30,40,45,60};
for(int i=0;i<4;i++)for(int game=0;game<2;game++)for(int mode=0;mode<2;mode++){
width=1280;height=720;limit=30;locked=1;
assert(Java_com_gta4port_MainActivity_applyDisplay(0,0,game,mode,caps[i])==0);
assert(width==(mode?640:1280)&&height==(mode?480:720)&&limit==caps[i]);
assert(locked==(i==0||i==3));}
assert(Java_com_gta4port_MainActivity_applyDisplay(0,0,1,1,17)==1);}
