# MixSpace

A JUCE desktop application that converts a finished song (WAV/MP3) into an interactive 3D
visualization of the mix, inspired by David Gibson's *Virtual Mixer* concept from
*The Art of Mixing*.

The app uses AI source separation and DSP analysis to split a track into its main
instruments, extract audio characteristics per instrument (level, stereo position, width,
frequency spectrum), and render a dynamic, real-time visualization of where each element
sits in the mix space during playback.

The goal isn't to perfectly reconstruct the original mix, but to provide an intuitive,
useful visual representation that helps people understand how the elements of a mix are
arranged in space.
