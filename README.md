# DSP Test Plugin

A JUCE-based audio effect plugin for developing, testing and
measuring custom DSP algorithms.

## Technology

- C++20
- JUCE 8.0.12
- CMake
- CPM
- Ninja

## Plugin formats

- Audio Unit (AU)
- VST3
- Standalone

## Build

Configure Debug:

```
cmake --preset debug
```

Build:

```
cmake --build --preset debug
```

Configure Release:

```
cmake --preset release
```

Build:

```
cmake --build --preset release
```

## DSP experiments

Planned algorithms:

- First-order low-pass filter
- Second-order resonant low-pass filter
- Waveshaping and saturation
- Oversampling
- Nonlinear filter designs

## Purpose

The plugin acts as a black-box DSP testing environment.

External analysis tools can send test signals through the plugin
and measure its output.
