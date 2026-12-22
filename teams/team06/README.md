# Sadykheir Art Gallery · گالری هنر

Phase 1 · Build the Plot · `team06` · Culture & Education · `CU-6` · 80 × 100 m

| Member | Student ID | GitHub |
|---|---|---|
| Arian Kheirandish | 40231413 | `ArianKheir` |
| Sadra Shadmehry | 40231062 | `sadrashadmehry` |

Sadykheir Art Gallery is a campus for art made by bending material and perception. From the street, *Unfolding* frames the Exhibition Hall entrance. Inside, a red-curtained lounge and an uncanny bare tree occupy the left side, while a warped checkerboard destabilizes the right side beneath a faceted copper-and-ivory ceiling. The west path leads past a walk-on star mosaic to the Print Room, with a roller press and proofs drying on a rack. The east side contains a Backrooms installation: a sparsely furnished yellow maze with low tiled ceilings and fluorescent-looking panels. It replaces the pottery studio and ceramic basin. Copper and sage maples tie the outdoor spaces together.

![Current site plan showing the buildings, maze layout, paths, gate, and sculpture](report/site-plan.png)

The current plan includes the enlarged Backrooms footprint and its street-facing exterior entrance. No physical hallway connects it to the hall. our initial intent was to use a teleport system to use the black and white hallway as an etrance to the backrooms but it stalled due to the restrictions of camera movement api.

## Surreal Exhibition Hall

[`surrealInterior()`](src/MyZone.cpp) replaces the central paper sails and small indoor paintings while retaining the hall's entrance, roof hierarchy, and two reusable benches. All installations inherit the hall's local frame.

- **Far left:** closed pleated red curtains cover the full left wall and the lounge's rear wall. One upholstered chair backs onto the left curtain wall; two adjacent chairs back onto the rear curtain wall, with a small table in front and a faceted statue behind the pair.
- **Near left:** a closed, tapered bare tree has angular branches and an irregular fleshy head. Opposite the chairs, the near wall contains an actual circular opening and a 3.4 m-deep checkerboard funnel. The colored mesh twists, tapers, and darkens toward a closed black end; no image texture is used for the vortex. The wall and canopy are cut around the recess, and the former blue upper wall is replaced with neutral plaster.
- **Center rear:** the supplied David Lynch portrait is centered behind the two benches, replacing the small abstract paintings.
- **Above:** `facetedCeiling()` builds 60 closed panels with low, off-center apexes, creating copper, rust, gold, and ivory triangular facets. Six small turned downlight housings sit at selected apexes. These are luminous-looking surfaces, not additional scene lights. The original exterior roof and its hierarchy remain intact above the new ceiling.
- **Right:** a flat checkerboard uses nonlinear vertex spacing and a shaded trough to suggest a downward bend. A continuous black-and-ivory zigzag ceiling sags toward a small red door. Both striped inner walls taper toward the end door, inside a separate straight black enclosure. A separate straight black partition meets the near and rear walls, with a short return closing the lining's front edge and a side doorway retaining access. The floor remains level and walkable; overlapping colliders follow the walls and ceiling.
- **No portal:** the wall beside the red door is plain black. The Backrooms installation is accessed through its exterior entrance; no camera or core changes are made.

The geometry is implemented in [`SurrealInterior.cpp`](src/SurrealInterior.cpp) and [`MyZone.cpp`](src/MyZone.cpp) using classic OpenGL only. Curtains, furniture, sculpture, vortex, ceiling panels, and branches are original meshes. The David Lynch portrait is the only imported image, loaded once at 657 × 1024 pixels. Three original 128 × 128 textures for wallpaper, carpet, and ceiling tiles are generated in `makeBackroomsTexture()` and uploaded through `Context::createTexture()` during `init()`. Texture state is scoped. There are no imported models, new lights, or moving parts.

## Backrooms installation

`backrooms()` in [`MyZone.cpp`](src/MyZone.cpp) occupies x = 16.4…34.8 m and z = -4…39 m. A seeded depth-first traversal creates a connected 4 × 9 maze. Every partition is drawn and registered as a collider from the same data. The installation has yellow diamond-pattern wallpaper, worn carpet, skirting, a low tiled ceiling, and 33 fluorescent-looking panels; three positions are deliberately left dark. Twelve wooden chairs, wardrobes, and drawer cabinets sit near cell edges; two are upside down and two intersect a wall. The front entrance near x = 23.35 m, z = 39 m connects to the forecourt with paving. Collision-path testing reached all 36 maze cells from this entrance.

The pottery studio, kiln, wheels, shelves, and basin are removed. Trees, beds, and one bench that overlapped the enlarged footprint are also removed. No connecting hallway remains.

![Red-curtained lounge and chevron floor](report/red-room.png)
![Warped checkerboard and narrowing frames](report/optical-corridor.png)
![Uncanny tree near the entrance](report/uncanny-tree.png)
![David Lynch portrait behind the benches](report/lynch-portrait.png)
![Recessed checkerboard vortex in the near wall](report/wall-vortex.png)
![Straight partition and optical-room side doorway](report/corridor-entry.png)
![Faceted main-hall ceiling](report/faceted-ceiling.png)
![Yellow maze interior](report/backrooms.png)
![View through the maze's exterior entrance](report/backrooms-entry.png)

## Phase 1 coverage

| Brief requirement | Implementation |
|---|---|
| Complete ground and paths | [`grounds()` and `gardens()`](src/MyZone.cpp) cover the site with a 9 × 11 landscape grid, a paved forecourt, three connecting approaches, a rear loop, and planted beds. The gate approach uses the plot’s actual frontage and gate width. |
| Three main structures, eight parts each, one over 8 m | [`exhibitionHall()`](src/MyZone.cpp) rises to about 11.6 m and has 18 façade fins after clearing the vortex opening. `printRoom()` pairs 11 roof fins with an off-center entry and a wide window. `backrooms()` contains 24 internal maze partitions, exterior walls, skirting, a ceiling, and 33 panel fixtures. All three public entrances face the street. |
| Street-visible landmark with five parts and height ≥ 4 m | [`ribbonCourt()`](src/MyZone.cpp) assembles the 11 m-tall *Unfolding* from a closed ribbon, three plinth layers, two mounts, and a two-piece plaque. |
| Translation, rotation, nonuniform scale and a non-Y rotation | [`Placement::apply()` and `block()`](src/GalleryGeometry.cpp) place objects and scale the unit box. The mullions, façade fins, and canopy rafters each use three different scale factors. The relief folds, sign strokes, and branches rotate about Z. |
| Two rotations about an off-center point | [`openDoor()`](src/MyZone.cpp) swings the two door leaves by ±65° about their respective outer jambs. The three pivot calls are labeled in place. |
| Three reusable multi-part geometries, five placements each | [`artwork()`, `seat()`, and `bollard()`](src/GalleryGeometry.cpp) are reused 6, 11, and 14 times. Each object type has a distinct placement rule or table with varying yaw or scale. |
| Two closed handmade meshes with at least ten faces in one | [`ribbon()`](src/GalleryGeometry.cpp) emits 192 quads around a closed swept section. `galleryDoor()` and `foldedRoof()` use closed polygon extrusions. `ceramicVessel()` closes both the base and the interior bottom of the revolved profile. |
| Three nested local frames and twelve leaf-level parts | [`exhibitionHall() → hallRoof()`](src/MyZone.cpp) nests the hall, roof assembly, and individual roof bays. Each bay owns 14 separate mullions and a folded roof leaf. |
| City contract and static discipline | [`FoldGallery`](src/MyZone.cpp) loads the portrait and creates three procedural material textures plus the mirror map, compiles static geometry, and registers colliders during `init()`. Draw calls use classic OpenGL and the SDK. The plot uses zero additional lights and zero moving objects. No core or camera code is changed. |

## Math in code

The left door starts at `c = (−2, 0.18, 12.2)` in hall space. Its outer hinge is `p = (−1, 0, 0)` in leaf space. The hall origin is `h = (0, 0, −25)` in plot space. With homogeneous column vectors, the calls in `exhibitionHall()` and `openDoor()` give the following product.

```text
M = T(h) · T(c) · T(p) · Ry(−65°) · T(−p)
```

Read from right to left. Move the hinge to the origin, rotate the leaf about Y, restore the hinge in leaf coordinates, then place the leaf in the hall and the hall in the plot. As a check, applying the three pivot factors to `p` gives `p` back.

Use the front vertex at the upper-right chamfer in the mesh from `galleryDoor()`, where `v = (1, 2.50, 0.075, 1)`. For `Ry(θ)`, `x′ = cos(θ)x + sin(θ)z` and `z′ = −sin(θ)x + cos(θ)z`. Here `cos(−65°) ≈ 0.422618` and `sin(−65°) ≈ −0.906308`.

| Step | Position in metres, rounded to six decimals |
|---|---|
| `T(−p) · v` | `(2, 2.500000, 0.075000, 1)` |
| `Ry(−65°)` | `(0.777263, 2.500000, 1.844312, 1)` |
| `T(p)` | `(−0.222737, 2.500000, 1.844312, 1)` |
| `T(c)` | `(−2.222737, 2.680000, 14.044312, 1)` |
| `T(h)` | `(−2.222737, 2.680000, −10.955688, 1)` |

In an evidence build, a magenta sphere of radius 0.105 m was drawn directly in plot coordinates at the calculated position. It sits on the chamfer vertex. [Vertex verification image](report/door-vertex.jpg)

### Transform order experiment

The evidence build swapped `T(p)` and `Ry(−65°)` for the left leaf only. The faulty product becomes `Ry(−65°) · T(p) · T(−p) = Ry(−65°)` in leaf space. That rotates around the center of the bottom edge. The hinge shifts by approximately `(+0.5774, 0, −0.9063)` m and the leaf pulls away from its jamb. Both photographs use the same camera and time. The submitted scene uses the original order.

| Correct pivot | Swapped calls |
|---|---|
| ![The leaf is attached to the jamb](report/door-correct.jpg) | ![The leaf is displaced after the calls are swapped](report/door-swapped.jpg) |

### Hall hierarchy

```text
Plot coordinates
└─ Exhibition Hall       T(0, 0, −25)
   └─ Roof assembly       T(0, 8.35, −0.65)
      └─ Bay i (0–2)      T(18(i−1), 0, 0)
         ├─ Folded panel  S(17.7, 3.25, 24.8)
         ├─ Glazing, bronze ridge, end trim  T(local center) · S(part size)
         └─ Mullion j (0–13)
                          T(9.17, 1.42, 1.78(j−6.5)) · S(0.15, 2.48, 0.13)
```

All child placements use their immediate parent's coordinates. Change `kHall` to move the entire assembly, including furniture and colliders. Nonuniform scale occurs at the part level.

## Bonus techniques

### Static display list

`FoldGallery::init()` records the architecture and fixed props once using `GL_COMPILE`. `draw()` replays that list, with a direct-drawing fallback for allocation failure. The later mirror sculpture is drawn separately because its reflection coordinates depend on the viewer; its fixed vertices and normals are cached during initialization. The historical display-list performance experiment below predates this addition and does not establish full display-list bonus coverage for the mirror revision.

On the same Apple M5, the median of three 90-frame checker averages was 2.730 ms with direct submission and 2.604 ms with the display list, a reduction of about 5%. These timings were recorded before the foliage reduction; current checker measurements are listed below.

Before the final taped-frame removal, the Windows Release build with Ninja and g++ 13.2 passed `check team06` and lint on 2026-12-05. That Intel UHD Graphics run measured 73,956 vertices per frame, four textures, and 203 colliders, with an average `draw()` time of 5.28 ms and zero failures or warnings. The subsequent frame removal was not rebuilt or tested at the user's request; these measurements describe the preceding revision.

### Canopy shear

`pavilionCanopy()` applies a shear to the Print Room awning using `glMultMatrixf()`. With `k = +0.23`, a point at depth `z` slides by `+0.23z` along X. The two posts under the awning are placed using the same rule.

```text
    ⎡ 1  0  k  0 ⎤
A = ⎢ 0  1  0  0 ⎥
    ⎢ 0  0  1  0 ⎥
    ⎣ 0  0  0  1 ⎦

OpenGL column-major array
[ 1,0,0,0,   0,1,0,0,   k,0,1,0,   0,0,0,1 ]
  indices 0–3   4–7       8–11      12–15
```

The shear coefficient is at index 8. Only X uses Z; Y, Z and w pass through.

### Recursive plant

`gardenTree()` calls `branch()` at depth 3. Each nonterminal branch places two shorter branches on its curved centerline and rotates them about Y and Z. The result is seven tapered branches and four terminal sprays of nine folded leaves per tree. Leaves follow a golden-angle spiral and attach to the branch by stems. Each tree submits `56 + 6 × 44 + 36 × (24 + 2) = 1,256` immediate-mode vertices, or 1,728 triangle corners and line endpoints after expanding the bark strips and caps. The site contains eight recursive outdoor trees, plus the separate bare-tree sculpture inside the hall.

### Surface of revolution

`ceramicVessel()` uses nine `(radius, height)` samples and nine angular slices for the six small downlight housings in `facetedCeiling()`. Each is scaled and turned upside down to form a metallic reflector. The function computes `Ry(θ) · (r, y, 0) = (r cos θ, y, −r sin θ)` for every ring and joins successive rings with quads. The final samples roll inward across the rim and descend to the inside floor. The inner and outer bottoms are capped with triangles. Small white disks at the openings suggest lamps without adding OpenGL lights.

## CityLab views

The current interior PNGs above use CityLab's `--screenshot` command at fixed noon camera poses. Current gate and aerial PNGs come from the checker. Original F12 images remain as historical evidence for the unchanged door experiment, Print Room, ribbon, and mosaic.

- [Current gate at a visitor’s eye height](report/gate-current.png)
- [Current aerial view](report/aerial-current.png)
- [Close view of *Unfolding*](report/ribbon.jpg)
- [Red Room interior](report/red-room.png)
- [Optical corridor](report/optical-corridor.png)
- [Uncanny tree](report/uncanny-tree.png)
- [David Lynch portrait](report/lynch-portrait.png)
- [Print Room interior](report/print-room.jpg)
- [Faceted main-hall ceiling](report/faceted-ceiling.png)
- [Backrooms installation](report/backrooms.png)
- [Mosaic Terrace](report/mosaic-terrace.jpg)

## Contributions and sources

With sadra shadmehry as the main innovative architect, Both members worked together in pair throughout the project and share equal responsibility for all implementation, design, documentation, and validation.

| Member | contribution |
|---|---|
| Arian Kheirandish | Main-hall architecture and hierarchy; Print Room,  outdoor grounds and reusable props, portrait and mirror sculpture; pivot transformations and mesh documentation. |
| Sadra Shadmehry | Backrooms maze and furniture; Red Room, landmark, faceted ceiling, optical corridor, site plan, integration and validation documentation. |

The zone uses CityLab SDK primitives and original geometry, plus the user-supplied David Lynch portrait listed in [`assets/README.md`](assets/README.md). There are no imported 3D models.

For the surreal interior revision, the user supplied visual references to the Red Room and tree in David Lynch and Mark Frost's *Twin Peaks*, optical checkerboard-floor and vortex photographs, a striped room/ceiling photograph, a faceted metallic ceiling, and Backrooms-like yellow interiors. These guided the original geometry and are not bundled as textures. The bundled portrait is David Lynch (1990), photographed by Alan Light and sourced from Wikimedia Commons under CC BY 2.0; it is resized to 657 × 1024 pixels and converted to PNG. See [asset attribution](assets/README.md) for the source and license links. OpenAI Codex translated the user's art direction into C++ geometry, generated the three material textures, built the maze and ceiling, integrated the portrait, adjusted the foliage budget, updated this documentation, built with Ninja/g++, and ran CityLab checks and collision-path measurements. The statue and furniture are original simplified interpretations, not imported replicas. The contribution statement above was confirmed by the team. The previous Amazon/Google Images portrait, which had no verified reuse license, has been replaced.

## Latest local revision: daytime validation (2026-12-06)

The optical corridor again tapers symmetrically toward its red end door; its outer black partition stays straight. Twelve simple brown wooden furniture pieces (chairs, wardrobes, and drawer cabinets) have been added at maze-cell edges. Two are mounted upside down, and two cabinets intersect the outside wall.

The updated Ninja/g++ build and lint passed. A daytime-only variant of the checker, kept outside the submitted source, reported PASS with 79,032 vertices, four textures, and 236 colliders. Bounds, gate access, static geometry, daytime lights, and OpenGL usage passed. Average draw time was 7.81 ms, producing one performance warning. Collision-path tests reached all 36 maze cells, and noon screenshots confirmed the upright and upside-down chairs render. Nighttime execution and captures were explicitly skipped. The stock checker and all core files are unchanged; the daytime report is in `build/check-daytime/team06.json`.

## Mirror sculpture (2026-12-06)

`MirrorSculpture.cpp` adds an original closed, swept U-shaped sculpture with two tapered tips, on a plinth in front of the Lynch portrait. It uses 48 longitudinal sections and eight sides, with capped ends: 2,340 triangle corners. The sculpture stays fixed; only reflection coordinates respond to the viewer. Its collider leaves routes around the plinth.

`makeMirrorMap()` traces one CPU ray per pixel into an analytical room envelope during initialization, producing a 512 × 256 environment texture. It samples a chevron/checker floor, pleated red curtains, a faceted ceiling approximation, neutral/black walls, and the actual portrait pixels. `mirrorSculpture()` computes reflected view directions from each vertex normal and maps them to this texture, including longitude-seam handling. It uses classic immediate-mode OpenGL, with no shaders, VBOs, framebuffer objects, camera changes, extra lights, or imported models.

This is a static, single-origin ray-traced environment-map approximation, not full real-time scene ray tracing. It excludes self-reflections, exact per-point parallax, exact ceiling facets, and individual furnishings; the room map does not update with time of day. Geometry and normals are cached in `init()`; the per-frame work is limited to the view-dependent reflection coordinates and drawing.

The rebuilt scene passed daytime-only checking and lint: 81,408 vertices, five textures, 238 colliders, and no bounds or OpenGL errors. Average draw time was 6.10 ms, producing one timing warning. Collision-path checks still reached all 36 maze cells. Night checks were skipped as requested. Earlier timings and screenshots describe earlier revisions.

![Curved reflective sculpture in front of the portrait](report/mirror-sculpture.png)


## Final rubric audit and renamed facade (2026-12-06)

The facade now reads **SADYKHEIR ART GALLERY**, replacing FOLD. Internal `FoldGallery` class names retain their implementation identity.

![Renamed main-building sign](report/gallery-name.png)

| Rubric row | Points | Evidence and verification |
|---|---:|---|
| Design and complete plot | 15 | Three structures with more than eight parts each; hall height 11.6 m; 11 m landmark with more than five parts; designed landscape and approaches. Gate-to-interior collision paths pass for all three buildings and all 36 maze cells. Design quality remains an instructor judgment. |
| Translation, rotation, scale | 10 | All three occur in placements; mullions, facade fins and rafters have three unequal scale factors. Sign strokes and branches rotate about Z. |
| Rotation about a point | 5 | Two door leaves use labeled `T(p) R T(-p)` calls. Report gives local hinges, complete matrix product, numerical vertex and sphere image, and transform-order comparison. Independent GLM calculation agrees within 0.00001 m. |
| Reuse | 10 | Three original multipart types: six artworks, eleven seats and fourteen bollards, placed by tables/rules with rotation or scale variation. |
| Handmade meshes | 10 | Closed ribbon: 192 quads. Closed chamfered door body: eight triangles plus six quads (14 faces). An independent capture of the actual emitted vertices verifies every edge appears twice with opposite directions and positive signed volume for both meshes. |
| Hierarchy | 10 | Hall -> roof -> bay, with fourteen mullions per bay. Translating the hall frame by (2,0,1) translates its measured bounds by exactly that offset and leaves its vertex count unchanged. |
| Code and city compatibility | 30 | Release Ninja/g++ build with warnings as errors passes; lint passes. Daytime checker: PASS, zero failures, zero warnings, 83,244/100,000 vertices, five/16 textures, 238/400 colliders, draw average 4.64 ms on this machine. All measured bounds and GL balance pass. Only team06 files are changed. Night validation is deliberately excluded. |
| Report | 10 | Member records, paired equal contributions, idea, labeled site plan, minima table, math, hierarchy, transform-order experiment, vertex image and scene views are included. Portrait attribution identifies Alan Light, Wikimedia Commons, CC BY 2.0 and the resize/PNG conversion. Historical experiment images are identified above. |

Latest measurements supersede earlier revision counts. The outdoor geometry accounts for 4,176 ground, 2,148 landmark, 1,500 mosaic, 1,368 exhibit, 3,528 furniture and 17,028 garden vertices; hall 34,398, Print Room 7,584, Backrooms 9,168, the portrait quad (six additional corners when its texture is loaded) and separate mirror draw 2,340 bring the frame total to 83,244. These are expanded triangle corners and line endpoints, matching the checker.

Fresh gate and aerial views accompany this audit. Evidence harnesses stay outside the submitted repository; no camera or core edits are included. Performance depends on hardware. The full stock checker (including night), final submission/ZIP and each member's oral defense are not established by this local audit. Optional bonus eligibility, especially full display-list coverage after the mirror addition, is not guaranteed.

## Reflection optimization check (2026-12-08)

Static architecture already uses a display list. The mirror now computes reflection coordinates once for each of its 392 shared vertices, instead of repeating the calculation for 1,572 face corners every frame. Face-specific longitude seam correction is retained. A numerical guard also prevents a slightly negative floating-point `sin(pi)` from producing invalid tip coordinates through a fractional power.

An external comparison harness verified UV agreement within 0.000001, with identical positions and normals, at five camera locations including a coincident vertex; both reference and optimized calculations used the corrected tip formula. The rebuilt scene and lint pass. The final daytime-only checker reports 83,244 vertices, five textures, 238 colliders, zero failures and one timing warning (8.16 ms average draw). Before optimization the same checker measured 7.65 ms; timings vary, and this does not demonstrate a whole-scene speedup. Isolated mirror-draw medians were approximately 0.173 ms before and 0.170 ms after, a small difference that may be noise. No claim is made that the instructor's performance warning is eliminated. Night checks remain excluded.

## Phase 2 animation

| Moving element | What visitors see | Timing and implementation |
| --- | --- | --- |
| Uncanny tree | The trunk turns on its base while the crown turns relative to the trunk. | Automatic seven-second cycle. The trunk and crown use 34° and 38° amplitudes. See `uncannyTree` in `src/SurrealInterior.cpp` and `FoldGallery::update` in `src/MyZone.cpp`. |
| David Lynch portrait curtains | Two pleated panels gather at the sides, hold the reveal, then close. | Automatic ten-second cycle with 2.4-second opening and closing transitions. See `drawPortraitCurtains` and `FoldGallery::update`. |
| Backrooms chair | The inverted chair drops straight down, jumps up and down between flashes, then reappears at the ceiling. | Automatic 12-second cycle with 8.7 seconds of stillness before a drop that accelerates through 0.92 m over 1.18 seconds. See `drawFallingChair` and `FoldGallery::updateChair`. |
| Black-and-white floor | Checkerboard rows scroll toward the entrance while the visitor advances toward the red door. | Active after five metres into the hall. The rows move at the visitor's measured forward speed plus 5 m/s along the hallway. Gray markers travel with the rows. The pattern holds on stops and reversals. See `FoldGallery::updateFloor` and `narrowingGalleryFloor`. |
| Museum entrance leaves | The doors swing outward around the outer jambs while the central passage stays clear. | Approach opens the leaves, and **O** toggles holding them open. Each leaf swings 65° in 1.4 seconds. See `FoldGallery::updateDoor` and `openDoor`. |

**F8** resets the animation state. The entrance responds to the visitor's location again on the next update.

The easing function is `s(u) = 3u² − 2u³` with `u` clamped to [0, 1]. Its derivative, `6u − 6u²`, is zero at both endpoints. For a full 65° swing, the halfway point is 32.5°. When the door target changes, the current swing angle becomes the new starting angle.

The tree's transform chain is gallery placement → base → trunk yaw → crown yaw about the joint at (−0.05, 2.8, 0) in tree-local metres. If the crown joint is `p`, the crown transform follows the trunk transform and applies `T(p) Ry(crownYaw) T(−p)`. Both joints move together while the base stays fixed. The static meshes for the three sections are stored in display lists.
