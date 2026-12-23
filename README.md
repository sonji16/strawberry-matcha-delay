🍓🍵 **Strawberry Matcha Delay**🍓🍵 

A custom audio delay plugin built in JUCE / C++, featuring a hand-designed user interface and a real-time signal scope. 
This project focuses on pairing functional audio DSP with a polished, original front-end design.

<img width="633" height="697" alt="Screenshot 2026-05-12 at 1 38 37 PM" src="https://github.com/user-attachments/assets/cae3f87f-a299-4974-bc42-94e347981c26" />

**Overview**  
Strawberry Matcha Delay is a stereo delay effect with tempo sync, filters in the feedback path, and a live waveform display. 
It was built to explore both sides of audio plugin development: the signal processing and the visual/interaction design.

**Features**  
- Time — adjusts the delay time (1–2000 ms)
- Sync — locks the delay to the DAW's tempo: 1/4, 1/8, or 1/16, each straight, dotted, or triplet
- Tap — sets the delay time by tapping
- Feedback — controls how much of the delayed signal is fed back into the effect
- Mix — blends dry (input) and wet (delayed) signal
- Lowcut - a lowcut filter on the delayed signal, 12dB/oct by default (48dB/oct option).
- Highcut - a highcut filter on the delayed signal, 12dB/oct by default (48dB/oct option).
- Frequency window - a visualization of the lowcut and highcut filters among the frequency range. Interactive with the lowcut and highcut knobs.
- Real-time signal scope — live visualization of the audio waveform
- Custom UI — implemented with a custom JUCE LookAndFeel

**Built With**  
C++
JUCE framework
Projucer (project management / build configuration)

The Source/ folder contains the code. 

**Download**  
Get the `.pkg` installer (VST3 and AU, macOS 10.13 or later) from [Releases](https://github.com/sonji16/strawberry-matcha-delay/releases/latest).

⚠️ The plugin is not yet code signed. If macOS blocks the installer:
- macOS Ventura or later: **System Settings → Privacy & Security → Open Anyway**
- macOS Monterey or earlier: **System Preferences → Security & Privacy → General → Open Anyway**

**The Matcha Series**  
Sister plugin: [Earl Grey Matcha Spectral Panner](https://github.com/sonji16/earl-grey-matcha-spectral-panner)  

