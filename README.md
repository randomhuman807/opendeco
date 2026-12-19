# Open Deco v0.2.0 — prompt window milestone

An original Geode editor mod for AI-assisted decoration.

## What works in v0.2.0
- **OPEN DECO** button in the editor.
- Prompt window with a text box for describing the decoration (300 characters).
- Your last prompt is remembered between sessions.
- Reference-image picker (PNG/JPG, up to 10 MB) with a Clear button.
- "Generate" validates everything and shows a summary. **No AI is connected yet, and the level is never modified.**

## Source layout
- `src/main.cpp` — editor hook and button.
- `src/OpenDecoPopup.*` — the prompt window.
- `src/DecoRequest.*` — the request structure and validation helpers.

## Roadmap
1. ~~Editor button~~ (v0.1.0)
2. ~~Prompt window + image picker foundation~~ (v0.2.0)
3. Read the current editor selection without modifying the level.
4. Generation engine (rule-based first; AI optional later).
5. Before/after preview.
6. Insert objects only after approval, with undo support.

## Building
This is source code, not a compiled `.geode` package. You need the Geode SDK, Geode CLI, CMake, and a compatible compiler.

```bat
geode build
```

or, with `GEODE_SDK` set:

```bat
cmake -B build -A Win32
cmake --build build --config Release
```

## Compatibility notes
- `mod.json` targets Geode `v4.0.0` and GD `2.2081` on Windows. Match these to your installed SDK and client.
- The popup code uses the Geode v4 `Popup<>` / `EventListener<Task<>>` APIs. Geode v5 changed these; see the notes in the chat.
- Never put API keys in the source. A future AI connection should go through a backend you control.
