// Loads the installed plugins, saves their state, restores it into a fresh instance and compares every parameter.
#include <juce_audio_processors/juce_audio_processors.h>
#include <iostream>
using namespace juce;
int main (int c, char** v) { ScopedJuceInitialiser_GUI gui; int bad = 0;
 for (int a = 1; a < c; ++a) { String id (v[a]); std::unique_ptr<AudioPluginFormat> f;
  if (id.startsWith ("AudioUnit:")) f = std::make_unique<AudioUnitPluginFormat>(); else f = std::make_unique<VST3PluginFormat>();
  OwnedArray<PluginDescription> d; f->findAllTypesForFile (d, id);
  if (d.isEmpty()) { std::cout << "NOT FOUND " << id << "\n"; return 2; }
  std::cout << f->getName() << " | " << d[0]->name << " | " << d[0]->version << " | " << d[0]->manufacturerName << "\n";
  auto mk = [&] { String e; auto p = f->createInstanceFromDescription (*d[0], 48000, 512, e); if (! p) { std::cout << e << "\n"; std::exit (3); } p->prepareToPlay (48000, 512); return p; };
  auto run = [] (AudioPluginInstance& p) { AudioBuffer<float> b (2, 512); b.clear(); MidiBuffer m; for (int i = 0; i < 4; ++i) p.processBlock (b, m); };
  auto skip = [] (AudioProcessorParameter* p) { auto n = p->getName (40); return n == "Bypass" || n.contains ("MIDI"); };
  auto A = mk(), B = mk(), D = mk(); float x = 0.f;
  for (auto* p : A->getParameters()) { if (skip (p)) continue; p->setValue (p->getValue() > .5f ? .1f + x : .9f - x); x += .01f;   /* always far from the default */ }
  run (*A); MemoryBlock s; A->getStateInformation (s);
  A->setStateInformation (s.getData(), (int) s.getSize()); run (*A);   // snaps to real knob steps
  B->setStateInformation (s.getData(), (int) s.getSize()); run (*B);
  int ok = 0, n = 0, moved = 0;
  for (int i = 0; i < A->getParameters().size(); ++i) { auto* p = A->getParameters()[i]; if (skip (p)) continue; ++n;
   float av = p->getValue(), bv = B->getParameters()[i]->getValue(), dv = D->getParameters()[i]->getValue();
   moved += std::abs (bv - dv) > 1e-3f; bool k = std::abs (av - bv) < 1e-3f; ok += k; std::cout << (k ? "    ok   " : "    FAIL ") << p->getName (40) << ": default " << dv << ", saved " << av << ", restored " << bv << "\n"; }
  std::cout << "  restored " << ok << "/" << n << ", changed from default " << moved << "/" << n << "\n"; bad += ok != n || moved != n || n == 0; }
 return bad; }
