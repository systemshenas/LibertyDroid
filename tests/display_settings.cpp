#include <cassert>
#include <cstdio>
#include "rexglue_glue/eflc/gta4_aspect_policy.h"
#include "rexglue_glue/eflc/gta4_frame_limiter.h"
#include "third_party/rexglue/include/rex/ui/frame_pacer.h"
int main(){
 using namespace gta4::aspect;
 for(auto d : {Extent{2712,1220},Extent{1920,1080},Extent{2400,1080}}){
  assert((SelectExtent({640,480},"4:3",d)==Extent{640,480}));
 }
 assert((SelectExtent({1280,720},"auto",{2712,1220})==Extent{1280,575}));
 for(unsigned cap:{30,40,45,60}){
  assert(gta4::frame_limiter::IsSupportedLimit(cap));
  gta4::frame_limiter::State s{cap};
  for(unsigned i=0;i<cap;++i) gta4::frame_limiter::AdvanceDeadline(s,s.next_deadline_ns);
  assert(s.next_deadline_ns==1000000000);
 }
 rex::ui::FramePacer pacer;
 for(unsigned hz:{60,90,120}){
  pacer.Configure(45,1);pacer.SetRefresh(1000000000ULL/hz);
  assert(pacer.period()==22222222);
  assert((pacer.refresh()!=0)==(hz==90));
 }
 pacer.Configure(60,2);pacer.SetRefresh(8333333);assert(pacer.period()==16666666);
 puts("PASS: resolution fit, frame limits, pacing and mode change");
}
