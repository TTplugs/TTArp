#include "TTArpEngine.h"
#include <algorithm>
#include <cmath>

namespace ttar {
void NotePool::clear() { count_ = 0; }
bool NotePool::contains(uint8_t n) const { for (int i=0;i<count_;++i) if (notes_[i].note==n) return true; return false; }
bool NotePool::add(uint8_t n, uint8_t v) { if (contains(n) || count_==kMaxPool) return false; notes_[count_++]={n,v,order_++,true}; return true; }
bool NotePool::remove(uint8_t n) { for (int i=0;i<count_;++i) if (notes_[i].note==n) { if (latch_) { notes_[i].held=false; return true; } for(int j=i+1;j<count_;++j) notes_[j-1]=notes_[j]; --count_; return true; } return false; }
void NotePool::set_latch(bool e) { latch_=e; if (!e) { for(int i=count_-1;i>=0;--i) if(!notes_[i].held) { for(int j=i+1;j<count_;++j) notes_[j-1]=notes_[j]; --count_; } } }

bool Scheduler::push(Event e) { if (count_==kMaxEvents) return false; int i=count_; while(i>0 && events_[i-1].frame>e.frame) { events_[i]=events_[i-1]; --i; } events_[i]=e; ++count_; return true; }
void Scheduler::shift(uint32_t frames) { int w=0; for(int i=0;i<count_;++i) if(events_[i].frame>=frames) { events_[w]=events_[i]; events_[w].frame-=frames; ++w; } count_=w; }

Engine::Engine(double sr):sample_rate_(sr) { reset(); }
void Engine::reset() { pool_.clear(); scheduler_.clear(); step_=0; cursor_=0; running_=false; rng_=static_cast<uint32_t>(controls_[21])|1u; }
void Engine::set_control(int i,float v) { if(i>=0&&i<32) { controls_[i]=v; if(i==21) rng_=static_cast<uint32_t>(v)|1u; if(i==24) pool_.set_latch(v>=0.5f); } }
uint32_t Engine::random() { rng_=rng_*1664525u+1013904223u; return rng_; }
int Engine::step_frames() const { static const double divs[]={1,2,4,8,16,32,64}; int r=std::max(0,std::min(6,(int)controls_[2])); return std::max(1,(int)(sample_rate_*0.5/divs[r])); }
int Engine::selected_index(Style s) { const int n=pool_.count(); if(!n) return -1; switch(s) { case Style::Up: return cursor_%n; case Style::Down: return (n-1)-(cursor_%n); case Style::UpDown: { int p=(n==1?0:cursor_%(2*n-2)); return p<n?p:2*n-2-p; } case Style::Random: return random()%n; case Style::RandomOther: { int p=random()%n; if(n>1&&p==cursor_%n) p=(p+1)%n; return p; } case Style::Brownian: cursor_+=(random()%3)-1; break; case Style::RandomWalk: cursor_+=(random()%5)-2; break; default: break; } cursor_=(cursor_%n+n)%n; return cursor_; }
int Engine::output_note(int source,Mode mode) const { int base=static_cast<int>(controls_[31]); if(mode==Mode::Sample) return std::clamp(base+source,0,127); if(mode==Mode::Slice) return std::clamp(base+source,0,127); return std::clamp(source+static_cast<int>(controls_[17]),0,127); }
void Engine::midi(uint8_t st,uint8_t note,uint8_t vel) { uint8_t type=st&0xF0; if(type==0x90&&vel) pool_.add(note,vel); else if(type==0x80||(type==0x90&&!vel)) pool_.remove(note); }
void Engine::run(uint32_t frames) { scheduler_.shift(frames); if(!pool_.count()) return; const Mode mode=static_cast<Mode>(std::clamp((int)controls_[0],0,3)); const Style style=static_cast<Style>(std::clamp((int)controls_[1],0,9)); const int interval=step_frames(); int guard=0; while(step_*interval<frames && guard++<kMaxEvents/2) { int idx=selected_index(style); if(idx>=0 && (random()%100)<(uint32_t)std::clamp((int)controls_[10],0,100)) { const Note& n=pool_.at(idx); uint8_t ch=(uint8_t)std::clamp((int)controls_[30],1,16)-1; uint8_t out=(uint8_t)output_note(n.note,mode); uint32_t f=step_*interval; uint32_t gate=(uint32_t)std::max(1.0,interval*(std::clamp((double)controls_[3],1.0,200.0)/100.0)); scheduler_.push({f,(uint8_t)(0x90|ch),out,(uint8_t)std::clamp((int)(n.velocity*std::max(0.0f,controls_[15])),1,127)}); scheduler_.push({f+gate,(uint8_t)(0x80|ch),out,0}); } ++step_; ++cursor_; } }
} // namespace ttar p
