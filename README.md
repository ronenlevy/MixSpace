# MixSpace

MixSpace is a desktop application that turns music into an interactive visual experience, allowing producers to explore a mix's individual elements. Each track appears as a moving bubble whose position, size, and shape reflect its characteristics within the mix. I have been developing it independently in C++ with [JUCE](https://juce.com) since May 2026.

<p align="center">
  <img src="docs/mixspace.jpg" width="600" alt="One of my own mixes in MixSpace: each track is a bubble between two speakers, over a background of clouds">
</p>

<p align="center">
  <a href="https://ronenlevyaudio.com/#mixspace"><b>Demo video and project page</b></a>
  &nbsp;·&nbsp;
  <a href="https://ronenlevyaudio.com/assets/Ronen_Levy_Seeing_What_We_Hear.pdf"><b>Paper: Seeing What We Hear</b></a>
</p>

## Why I built it

During my music production studies, I came across David Gibson's *The Art of Mixing*, where each sound is represented as a sphere between two speakers. I found his visual approach surprisingly intuitive, and it led me to develop MixSpace. I had three main goals in mind:

1. To transform Gibson's concept into a modern, interactive tool.
2. To help producers visualize their own mixes.
3. To visualize existing songs using source separation models.

Its purpose is not to tell producers how their music should sound, but to give them a clearer view of what is happening in their mix.

## What a bubble shows

Each track is one bubble. The table lists what each of its properties shows and how it is measured.

| On screen | In the mix | How it is measured |
| --- | --- | --- |
| Left or right position | Panning | Level difference between the left and right channels |
| Height | Frequency, low to high | Representative frequency of the track, from an FFT, on a log scale |
| Size | Loudness | RMS level, adjusted for the ear's sensitivity |
| Width | Stereo width | Correlation between the left and right channels |
| Front or back | Depth | A score from loudness, punch, and presence, compared across tracks |
| Color | Identity only | Not measured |

Depth is relative. MixSpace does not ask how far away a sound is. It asks which tracks sound closer than the others right now. Bubbles judged closer are painted on top of the others, and bubbles further back are more transparent.

## Two ways to start

MixSpace accepts two kinds of input. A producer can load their own tracks, one audio file per instrument, or a finished song, which MixSpace first splits into tracks on the user's own computer, so nothing is uploaded.

A finished song is separated in two steps. First, the six-source version of [HTDemucs](https://doi.org/10.1109/ICASSP49357.2023.10096956) splits the song into vocals, bass, guitar, piano, drums, and other. Then a second model, MDX23C DrumSep (a community model by aufr33 and jarredou), splits the drums into kick, snare, toms, hi-hat, ride, and crash. The result is up to 11 tracks. Both models run through the open-source [audio-separator](https://github.com/nomadkaraoke/python-audio-separator) package in a separate process, keeping the interface responsive throughout separation.

## Problems and open questions

Working on MixSpace raised technical problems and questions beyond the tool itself. A bubble's height shows its track's frequency, initially estimated from the strongest peak in the spectrum. That peak is often a harmonic, so a bass appeared an octave too high, and MixSpace now takes the lowest peak at least 40% as strong as the strongest. Separated stems also carry quiet leakage from other instruments, so bubbles remain hidden below a small level threshold, preventing "ghost" bubbles.

One problem remains. When a song has multiple guitar parts, separation returns them all as one stem, so a chord part and a lead line share one bubble. I tried melody tracking, chord recognition, stereo cues, and multi-pitch estimation to distinguish the parts. Some picked out parts of a guitar solo, but none was reliable enough to include.

<p align="center">
  <img src="docs/stems.png" width="720" alt="A finished song gives a drum stem and a guitar stem. A second model splits the drum stem into six stems, and each one gets a bubble. All the guitar parts stay in one stem, which gets one bubble today and could get several.">
</p>

<p align="center"><em>Solid shapes show what MixSpace displays today. Dashed shapes show what the code allows once the parts can be separated.</em></p>

This led me to ask questions such as what information a meaningful visualization of a mix requires. I explore these questions in my paper, "[Seeing What We Hear](https://ronenlevyaudio.com/assets/Ronen_Levy_Seeing_What_We_Hear.pdf)."

## A generative background

While looking for ways to enhance the visualization, I came across Mariano Salcedo's work with Professor Eran Egozy, [Artificial Dancing Intelligence](https://proceedings.mlr.press/v303/salcedo26a.html), where the music's energy perturbs a growing neural cellular automaton (NCA). It inspired me to integrate a texture NCA as MixSpace's background.

I trained it in PyTorch, starting from the notebook published with [Self-Organising Textures](https://doi.org/10.23915/distill.00027.003). I exported only its learned rule to ONNX, and the app runs it in C++ with ONNX Runtime, one step per frame. The random part of each step stays in my code, so I can vary each region's speed, ultimately allowing the background around each bubble to respond to its track.

That connection is not in this version yet: the whole background moves at one speed. I am now exploring how musical features can be mapped to its behavior.

## Build and run

The build is set up for macOS on Apple Silicon. `CMakeLists.txt` expects ONNX Runtime from Homebrew, and CMake downloads JUCE the first time it runs.

```bash
brew install cmake onnxruntime
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/MixSpace_artefacts/Release/MixSpace.app/Contents/MacOS/MixSpace
```

Start the app from the repository root, because it looks for `model.onnx` and `Py_scripts/` in the folder it was started from. On the start screen, choose a folder of WAV files, one per track, and press Start. Each track has a button at the top of the window that mutes it.

Separating a finished song (MP3 or WAV) needs the Python side, set up once:

```bash
brew install ffmpeg python@3.11
python3.11 -m venv Py_scripts/venv
Py_scripts/venv/bin/pip install -r Py_scripts/requirements.txt
```

The first separation downloads the model weights, about 500 MB, into `Models/`. The separated tracks are saved in `OutputStems/`, and the visualization starts when the separation ends.

## Where things are

- `Source/AudioTrack/` plays the tracks and measures every block of audio on the audio thread. Each measurement goes into an atomic variable, and the interface reads the newest value 50 times a second.
- `Source/AudioAnalysis/` smooths the measurements and scores depth.
- `Source/UI/` holds the bubbles, the start screen, and the track buttons.
- `Source/NCAbackground/` runs the background model, `model.onnx`, with ONNX Runtime. `NcaModels/` also holds a second texture.
- `Source/StemSeparation/` starts `Py_scripts/separate.py`, which runs the two separation models.
