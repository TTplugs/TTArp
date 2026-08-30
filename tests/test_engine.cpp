#include "../src/TTArpEngine.h"
#include <cassert>
#include <iostream>
int main(){
 ttar::NotePool p; assert(p.add(36,100)); assert(!p.add(36,90)); assert(p.add(40,110)); assert(p.count()==2); assert(p.remove(36)); assert(p.count()==1);
 ttar::Scheduler s; assert(s.push({20,0x90,36,100})); assert(s.push({5,0x80,36,0})); assert(s.at(0).frame==5); s.shift(6); assert(s.at(0).frame==14);
 ttar::Engine a(48000), b(48000); a.set_control(21,42); b.set_control(21,42); a.set_control(10,100); b.set_control(10,100); a.midi(0x90,36,100); b.midi(0x90,36,100); a.run(24000); b.run(24000); assert(a.scheduled().size()==b.scheduled().size()); for(int i=0;i<a.scheduled().size();++i) assert(a.scheduled().at(i).data1==b.scheduled().at(i).data1);
 std::cout<<"TTArp engine tests passed\n"; }
