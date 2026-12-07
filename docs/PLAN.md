# Plan: Museum 3D World (DMET 502 Project 2)

Deadline: Saturday 12 Dec 2026, 11:59 PM
Theme: Museum | Player: human (first-person + third-person)

## Halls (suggested, edit freely)
- Hall 1: Ancient Egypt
- Hall 2: Natural History / Dinosaurs

## Models (8+ unique per hall, no repeats anywhere)
Hall 1: sarcophagus, Anubis statue, obelisk, canopic jar, pharaoh mask, pedestal, glass case, torch stand, papyrus table
Hall 2: T-rex skeleton, triceratops skull, fossil slab, ammonite fossil, volcano diorama, bench, info stand, rope posts, palm plant

## Interactive objects (different animation types)
| Hall | Object | Animation |
|---|---|---|
| 1 | Sarcophagus | lid slides open (translation) |
| 1 | Pharaoh mask | rotates (rotation) |
| 2 | T-rex skeleton | scales/pulses (scaling) |
| 2 | Fossil slab or volcano | glow (color change) |

## Lights per hall
Directional (ambient museum light), Point (torch / volcano), Spot (exhibit light)

## Steps
1. Pick theme, scenes, player model (done)
2. Install toolchain: compiler, CMake, Git
3. VS Code extensions: C/C++, CMake Tools, GLSL Lint
4. Libraries: GLFW, GLAD, GLM, Assimp, stb_image, Dear ImGui (+ audio)
5. Project structure and CMakeLists.txt
6. Window with OpenGL 3.3 core context
7. Share repo with team, one branch per feature
8. Collect and test-load 16+ textured models + player
9. Shader loader + basic shaders
10. Mesh/model loader; draw one model with model matrix
11. Delta time
12. Scene structure, ground, boundaries
13. Player movement (WASD + arrows, time-based)
14. Boundary clamping
15. First/third-person cameras + toggle
16. Populate Scene 1
17. Populate Scene 2 + scene-switch key
18. Directional light
19. Point light with attenuation
20. Spotlight with cutoff
21. Animate lights
22. Interaction data structure
23. E-key distance + angle check
24. Camera transition in/out
25. Four animations with reset
26. View buttons (Top, Front, Side, Perspective)
27. Top/Front/Side cameras frame whole scene
28. Horror toggle: camera shake, light flicker, object animations
29. Test horror in both scenes
30. Sound effects (bonus)
31. Check against the brief
32. Clean build from submit files only
33. Record 2-5 min video with voiceover (required order)
34. Zip [Team name]-[Name of one team member].zip, source only; submit
