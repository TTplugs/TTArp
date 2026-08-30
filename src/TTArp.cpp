#include "lv2/core/lv2.h"
#include "lv2/atom/atom.h"
#include "lv2/atom/util.h"
#include "lv2/midi/midi.h"
#include "TTArpEngine.h"
#include <algorithm>
#include <cstring>

namespace {
constexpr const char* URI="https://github.com/TTplugs/TTArp";
enum Port { MIDI_IN=0, MIDI_OUT=1, CONTROLS=2 };
struct Plugin { ttar::Engine engine; const LV2_Atom_Sequence* in=nullptr; LV2_Atom_Sequence* out=nullptr; const float* c[32]{}; Plugin(double sr):engine(sr){} };
static LV2_Handle instantiate(const LV2_Descriptor*,double sr,const char*,const LV2_Feature* const*) { return new Plugin(sr); }
static void connect(LV2_Handle h,uint32_t p,void* d) { auto* x=static_cast<Plugin*>(h); if(p==MIDI_IN)x->in=(const LV2_Atom_Sequence*)d; else if(p==MIDI_OUT)x->out=(LV2_Atom_Sequence*)d; else if(p<CONTROLS+32)x->c[p-CONTROLS]=(const float*)d; }
static void activate(LV2_Handle h) { static_cast<Plugin*>(h)->engine.reset(); }
static void run(LV2_Handle h,uint32_t n) { auto* x=static_cast<Plugin*>(h); for(int i=0;i<32;++i) x->engine.set_control(i,x->c[i]?*x->c[i]:0.0f); if(x->in) { LV2_ATOM_SEQUENCE_FOREACH(x->in,e) { if(e->body.type==1 && e->body.size>=3) { const uint8_t* m=(const uint8_t*)(e+1); x->engine.midi(m[0],m[1],m[2]); } } } x->engine.run(n); if(!x->out)return; const uint32_t cap=x->out->atom.size; x->out->atom.size=0; uint8_t* dst=x->out->body+8; uint32_t used=0; for(int i=0;i<x->engine.scheduled().size();++i) { const auto& e=x->engine.scheduled().at(i); if(used+sizeof(LV2_Atom_Event)+8>cap) break; auto* ev=(LV2_Atom_Event*)(dst+used); ev->time.frames=e.frame; ev->body.size=3; ev->body.type=1; std::memcpy(ev+1,&e.status,3); used+=sizeof(LV2_Atom_Event)+8; } x->out->atom.size=used+8; }
static void deactivate(LV2_Handle){} static void cleanup(LV2_Handle h){delete static_cast<Plugin*>(h);} static const void* ext(const char*){return nullptr;}
static const LV2_Descriptor D={URI,instantiate,connect,activate,run,deactivate,cleanup,ext};
}
extern "C" LV2_SYMBOL_EXPORT const LV2_Descriptor* lv2_descriptor(uint32_t i){return i==0?&D:nullptr;}
