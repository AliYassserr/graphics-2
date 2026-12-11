# Plan: Museum 3D World (DMET 502 Project 2)

Deadline: Saturday 12 Dec 2026, 11:59 PM
Theme: Museum | Player: human (first-person + third-person)

## Halls (suggested, edit freely)
- Hall 1: Ancient Egypt
- Hall 2: Natural History / Dinosaurs

## Models (8+ unique per hall, no repeats anywhere)
Format: OBJ + MTL + textures, converted from Sketchfab glTF. Origin at bottom centre, stands on y = 0, front faces +Z. Each model needs its own scale.
Hall 1 (Egypt, done, in assets/models/egypt/): sarcophagus, anubis, obelisk, canopic_jar, tut_mask, glass_case (transparent, draw last), papyrus, udjat_eye
Hall 2 (Dinosaurs, Mohamed sources): T-rex skeleton, triceratops skull, fossil slab, ammonite fossil, volcano diorama, bench, info stand, rope posts, palm plant
Player: human model (Mohamed sources)

## Interactive objects (brief: four objects must be interactive; read as 4 per scene, confirm with TA)
| Hall | Object | Animation |
|---|---|---|
| 1 | Sarcophagus | whole object slides (translation); lid is not a separate mesh |
| 1 | Tutankhamun mask | rotates (rotation) |
| 1 | Udjat eye | scales/pulses (scaling) |
| 1 | Anubis | colour change (tint) |
| 2 | T-rex skeleton | scales/pulses (scaling) |
| 2 | Fossil slab | colour change (tint) |
| 2 | Volcano diorama | rotates (rotation) |
| 2 | Info stand or bench | slides (translation) |

## Horror mode
Camera shake, light flicker, and non-interactive objects animate on their own (spin, bob). Owner: Mohamed (gameplay). Both halves read GameState.horror from src/scene.h.

## Shader contract (Ali)
Uniforms: model, view, projection, viewPos, vec3 tint (default 1,1,1, multiplies diffuse), directional light, point lights with attenuation, spot lights with cutOff and outerCutOff, intensity per light. Loader reads MTL d for opacity, enables blending, draws transparent objects last.

## scene.h conventions
- One world unit = one metre. Models stand on y = 0 and face +Z. Player is about 1.7 tall.
- Always use objectModelMatrix(obj) from scene.h. Order: translate, rotate Y, rotate X, rotate Z, scale. Never rebuild it elsewhere.
- Interaction animations write animOffset, animRotationDeg, animScale, tint and reset them afterwards. Horror writes horrorOffset, horrorRotationDeg, horrorScale only, so resetting one never wipes the other.
- interactCamOffset and interactCamTargetOffset are relative to the object position and rotate with the object's Y rotation. Use interactCamPosition(obj) and interactCamTarget(obj).
- Camera follows the lab convention: front = (cos yaw cos pitch, sin pitch, sin yaw cos pitch). playerStartYawDeg = -90 faces -Z, into the hall from +Z. Player model Y rotation = 90 - yaw (models face +Z). Movement uses a flat forward (y = 0, normalised). E is the interact key, so no E/Q up-down.
- Egypt model heights in units before scaling: tut_mask 115, canopic_jar 16.7, obelisk 9.1, sarcophagus 5.9, glass_case 2.6, anubis 1.8, udjat_eye 0.5, papyrus 2.1 wide 4.3. Set scales in scene_egypt.cpp first (mask about 0.01 to fit in the case), then choose interaction ranges.

## Ownership
Ali: rendering (shader, lights, Model/Mesh loader, scene_egypt.cpp), owns CMakeLists.txt and main.cpp.
Mohamed: gameplay (camera, player, movement, bounds, E-key interaction, animations, horror, scene_dino.cpp).
Shared contract: src/scene.h.

## Model credits
- "Sarcophagus" (https://sketchfab.com/3d-models/sarcophagus-3e8028d711e7492c9e82e06449d621a9) by SenYul (https://sketchfab.com/senyul), CC-BY-NC-4.0
- "Anubis statue" (https://sketchfab.com/3d-models/anubis-statue-e61dd206f9e14542a0bd0354c5e6faa9) by kuuvalas (https://sketchfab.com/kuuvalas), CC-BY-NC-4.0
- "Egyptian Obelisk" (https://sketchfab.com/3d-models/egyptian-obelisk-88d990ba831648728850517056169939) by Zambur (https://sketchfab.com/Zambur), CC-BY-4.0
- "Canopic Jar" (https://sketchfab.com/3d-models/canopic-jar-56611e8f79d341c39fbdfc75b22e896d) by Mateus Schwaab (https://sketchfab.com/Mehrus), CC-BY-4.0
- "Tutankhamun Gold Mask" (https://sketchfab.com/3d-models/tutankhamun-gold-mask-992c57047cdf4412b970ad798d5ad0c9) by amirfiala1, CC-BY-4.0
- "Museum Showcase - Die Vitrine" (https://sketchfab.com/3d-models/museum-showcase-die-vitrine-8ac020233ece4deabdb308e19b1453ba) by Samuel Francis Johnson (https://sketchfab.com/oneironauticus), CC-BY-4.0
- "egyptian papyrus" (https://sketchfab.com/3d-models/egyptian-papyrus-7f2250beb53c4f4c9be2c5f1f652af06) by Austin Beaulier (https://sketchfab.com/Austin.Beaulier), Sketchfab Standard
- "Udjat Eye of Ra, 1297-1185 BCE" (https://sketchfab.com/3d-models/udjat-eye-of-ra-1297-1185-bce-7300d219ed944585ace4b2509bef4f6e) by Minneapolis Institute of Art (https://sketchfab.com/artsmia), CC0-1.0
- "Tyrannosaurus Rex skeleton" (https://sketchfab.com/3d-models/tyrannosaurus-rex-skeleton-77e21c4e5d65468bbe11780ae0557b95) by Rigsters (https://sketchfab.com/rigsters), CC-BY-4.0
- "Triceratops Skull" (https://sketchfab.com/3d-models/triceratops-skull-00099fa513df45a8a6e1f70013e0f695) by James (https://sketchfab.com/james), CC-BY-4.0
- "Ammonite, Science Zone UK" (https://sketchfab.com/3d-models/ammonite-science-zone-uk-d0c620986bf142bd9ccdae83bc83a59e) by Thomas Flynn (https://sketchfab.com/nebulousflynn), CC-BY-4.0
- "Bench" (https://sketchfab.com/3d-models/bench-650da2a0bad0426dac2ad5bfc3e5df20) by local.yany (https://sketchfab.com/local.yany), CC-BY-4.0
- "Museum Sign" (https://sketchfab.com/3d-models/museum-sign-184739e8725a49ebb2366461a7c06299) by irons3th (https://sketchfab.com/irons3th), CC-BY-4.0
- "Rope Barrier" (https://sketchfab.com/3d-models/rope-barrier-72f49afbd0a2408690874f3bd8f9ef05) by MaX3Dd (https://sketchfab.com/MaX3Dd), Sketchfab Standard
- "Tropical Plants Pack M02P" (https://sketchfab.com/3d-models/tropical-plants-pack-m02p-2f093afb792742438f0f7ba7eaab90f0) by MozzarellaARC (https://sketchfab.com/mozzarellaARC), CC-BY-4.0
- "Volcano V1" (https://sketchfab.com/3d-models/volcano-v1-cf92d35ac0c34b71a44870959ed3abc3) by JayT3D (https://sketchfab.com/beardyjosh), CC-BY-4.0
- "Dinosaur Fossil Skeletons (high-poly & low-poly)" (https://sketchfab.com/3d-models/dinosaur-fossil-skeletons-high-poly-low-poly-3d2223f629c946db8f24ba305c41c08f) by Jungle Jim (https://sketchfab.com/jungle_jim), CC-BY-4.0, low-poly version used
- "Old Egg" (https://sketchfab.com/3d-models/old-egg-c01cdbdceda842b3be5d63b57de2d3f8) by Ret.ouchs (https://sketchfab.com/ret.ouchs), CC-BY-4.0
- "Low Poly Male" (https://sketchfab.com/3d-models/low-poly-male-7d601a034c1c45e68151bddf386e48b3) by Loves_Art (https://sketchfab.com/Loves_Art), CC-BY-4.0, player model
- "Egyptian Column" (https://sketchfab.com/3d-models/egyptian-column-288240111c3e4d68867b932448db1bb4) by miholecz (https://sketchfab.com/miholecz), CC-BY-NC-4.0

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
