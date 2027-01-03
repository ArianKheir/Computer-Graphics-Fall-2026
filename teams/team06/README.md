# Sadykheir Art Gallery · گالری هنر

Phase 1 · Build the Plot · `team06` · Culture & Education · `CU-6` · 80 × 100 m

[Phase 3 report and evidence](#phase-3)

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

The geometry is implemented in [`SurrealInterior.cpp`](src/SurrealInterior.cpp) and [`MyZone.cpp`](src/MyZone.cpp) using classic OpenGL only. Curtains, furniture, sculpture, vortex, ceiling panels, and branches are original meshes. The David Lynch portrait is the only imported image, loaded once at 657 × 1024 pixels. Three original 128 × 128 textures for wallpaper, carpet, and ceiling tiles are generated in `makeBackroomsTexture()` and uploaded through `Context::createTexture()` during `init()`. Texture state is scoped. The Phase 1 installation was static and used original meshes and the city's lights.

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
![Yellow maze interior](report/backrooms.jpg)
![View through the maze's exterior entrance](report/backrooms-entry.jpg)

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

- [Current gate at a visitor’s eye height](report/gate-current.jpg)
- [Current aerial view](report/aerial-current.jpg)
- [Close view of *Unfolding*](report/ribbon.jpg)
- [Red Room interior](report/red-room.png)
- [Optical corridor](report/optical-corridor.png)
- [Uncanny tree](report/uncanny-tree.png)
- [David Lynch portrait](report/lynch-portrait.png)
- [Print Room interior](report/print-room.jpg)
- [Faceted main-hall ceiling](report/faceted-ceiling.png)
- [Backrooms installation](report/backrooms.jpg)
- [Mosaic Terrace](report/mosaic-terrace.jpg)

## Contributions and sources

With sadra shadmehry as the main innovative architect, Both members worked together in pair throughout the project and share equal responsibility for all implementation, design, documentation, and validation.

| Member | contribution |
|---|---|
| Arian Kheirandish | Main-hall architecture and hierarchy; Print Room,  outdoor grounds and reusable props, portrait and mirror sculpture; pivot transformations and mesh documentation. |
| Sadra Shadmehry | Backrooms maze and furniture; Red Room, landmark, faceted ceiling, optical corridor, site plan, integration and validation documentation. |

The zone uses CityLab SDK primitives and original geometry, plus the user-supplied David Lynch portrait listed in [`assets/README.md`](assets/README.md). There are no imported 3D models.

For the surreal interior revision, the team used visual references to the Red Room and tree in David Lynch and Mark Frost's *Twin Peaks*, optical checkerboard-floor and vortex photographs, a striped room/ceiling photograph, a faceted metallic ceiling, and Backrooms-like yellow interiors. These guided the original geometry. The bundled portrait is David Lynch (1990), photographed by Alan Light and sourced from Wikimedia Commons under CC BY 2.0. It is resized to 657 × 1024 pixels and converted to PNG. The statue and furniture use original geometry. [Asset attribution](assets/README.md)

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

## Phase 2 · Animate the Plot

*Counterform* is an abstract ribbon sculpture that folds through two unequal loops. The folds alternate copper and ivory, with charcoal inlays that recall the gallery's optical room. Its open silhouette changes as it circles *Unfolding*, revealing alternating views of the sky and courtyard through the ribbon. The fountain sits east of the entrance walk at plot coordinates `(9.5, 0, 40)`, with its 2.8 m outer radius clear of the 10 m gate approach. Inside, the door and curtains cue entry and reveal, and the tree, checkerboard, and inverted chair animate the surreal exhibits.

Press **P** at the plot to toggle the Bézier curve, control polygons, and midpoint marker. **O** toggles the entrance hold-open control. **F8** restores *Counterform* to its starting pose, resets the seeded fountain and indoor animations, clears the door hold, and hides the path guide. The entrance responds to proximity again on the following update.

### Required minimums

| Brief requirement | Team 6 implementation |
|---|---|
| At least six moving elements across three areas, with one visible from the street gate | Seven distinct elements across the forecourt, hall entrance, exhibition hall, and Backrooms. Each pair of door leaves or curtain panels counts once, and the full fountain counts once. *Counterform* and the fountain are visible from the gate. |
| Three nested levels with two simultaneous joints, each moving at least 30° or 1 m | Fixed base, turning trunk and turning crown. The two Y joints have respective amplitudes of 34° and 38° and a seven-second period. `uncannyTree()` in [SurrealInterior.cpp](src/SurrealInterior.cpp). |
| Two eased motions of at least one second, including a key-triggered off-center rotation of at least 45° | The **O** entrance control uses a 65° swing in 1.4 s at each outer jamb. The portrait curtains run automatically and take 2.4 s for each opening or closing transition. Reversal uses the current door angle as its new start. `openDoor()`, `updateDoor()` and `drawPortraitCurtains()` in [MyZone.cpp](src/MyZone.cpp). |
| At least three cubic Bézier pieces, 30 m of path, a forward-facing traveler, C¹ continuity, and a guide key | Four cubics form a 75.438 m loop with an equal derivative at every join. The sculpture's front faces along +Z and follows the analytical tangent. **P** shows the route, handles, and measured midpoint. `CourtyardSculpture` in [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp). |
| At least 100 simultaneous particles with Euler integration, two acceleration terms, randomized emission, and an age-dependent appearance | 192 simultaneous drops use fixed Euler substeps accumulated from `frame.dt`, with gravity and linear drag. Azimuth, tilt, launch speed and lifetime are sampled separately. Drop width and color vary with age. `CourtyardFountain` in [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp). |
| Phase 1 integration, reset, and city compatibility | The hall, Print Room, Backrooms pavilion, landmark, paths and reusable structures remain part of the plot. `FoldGallery` in [MyZone.cpp](src/MyZone.cpp) separates updates from the const draw. The stock checker detects moving geometry and verifies gate access. |

### Moving elements

| Element and area | Purpose | Trigger and parameters | Animation principle |
|---|---|---|---|
| *Counterform*, forecourt | Pairs the material of *Unfolding* with the optical corridor's black-and-ivory palette. The ribbon reveals a different silhouette as it moves. | Automatic at 4.0 m/s, one circuit in 18.86 s with up to 18° of roll about the route tangent. | Motion on an arc. Pitch and heading follow the tangent, and the gradual roll exposes both sides of the ribbon. |
| Fountain, east forecourt | Gives the courtyard basin a continuous water feature visible from the street. | 192 drops launch automatically at 5.9–7.2 m/s. | Arcs and follow-through. Gravity pulls the crest down, and the older drops narrow and darken. |
| Museum entrance leaves | Opens the central passage for arriving visitors. | Proximity or **O** triggers a 65° outward swing around each jamb over 1.4 s. | Slow in and out. The two leaves mirror one shared eased state. |
| Uncanny tree, Red Room | Makes the tree read as a jointed sculpture with an independently turning crown. | Automatic seven-second cycle with 34° trunk and 38° crown amplitudes. | Overlapping action. The crown inherits the trunk turn, with its own phase offset. |
| Portrait curtains, exhibition hall | Stages and frames the portrait reveal. | Automatic ten-second loop with 2.4 s transitions and 3.5 s fully open. | Squash and stretch across the fabric width as each set of pleats gathers at its fixed outer edge. |
| Checkerboard floor, optical room | Supports the illusion of a receding floor as the visitor approaches the red door. | Forward movement past 5 m sets the target to camera speed plus 5 m/s. A 0.18 s response smooths acceleration and braking. | Follow-through. Gray inlays move with the rows as the floor gathers speed and settles. |
| Inverted chair, Backrooms | Defies gravity as a kinetic installation among the still furniture. | Automatic 12 s loop with a 7.65 s anticipation hold, a 0.92 m fall over 1.18 s, a 0.20 m rebound, then a 1.70 s return. | Anticipation and follow-through. The drop, rebound, and return meet without a position or speed jump. |

### Math in code

#### Bézier loop

The four cubic control polygons are specified in plot-local metres as `(x, y, z)`.

| Segment | P₀ | P₁ | P₂ | P₃ |
|---|---|---|---|---|
| 0 | (0, 7, 38) | (6, 7.5, 38) | (11, 7.5, 32) | (11, 8, 25) |
| 1 | (11, 8, 25) | (11, 8.5, 18) | (6, 9, 12) | (0, 8.5, 12) |
| 2 | (0, 8.5, 12) | (−6, 8, 12) | (−11, 8, 18) | (−11, 7.5, 25) |
| 3 | (−11, 7.5, 25) | (−11, 7, 32) | (−6, 6.5, 38) | (0, 7, 38) |

At each join the two endpoint positions are equal. The derivative leaving the preceding segment is `3(P₃ − P₂)`, and the derivative entering the next is `3(Q₁ − Q₀)`. The equality holds numerically at all four joins, including the loop seam.

| Join | Shared endpoint | Derivative on both sides, metres per unit parameter |
|---|---|---|
| 0 → 1 | (11, 8, 25) | (0, 1.5, −21) |
| 1 → 2 | (0, 8.5, 12) | (−18, −1.5, 0) |
| 2 → 3 | (−11, 7.5, 25) | (0, −1.5, 21) |
| 3 → 0 | (0, 7, 38) | (18, 1.5, 0) |

At `u = 0.5` on segment 0, de Casteljau takes the adjacent midpoints `(3, 7.25, 38)`, `(8.5, 7.5, 35)`, and `(11, 7.75, 28.5)`. The second round gives `(5.75, 7.375, 36.5)` and `(9.75, 7.625, 31.75)`. Their midpoint is **(7.75, 7.5, 34.125)**, marked by the magenta sphere in the route photograph.

`CourtyardSculpture::init()` accumulates chord lengths with 160 intervals per cubic. Each frame, `setPose()` binary-searches the distance table for `(4.0 × time) mod 75.4382` and interpolates the neighboring parameter values. It evaluates the cubic with de Casteljau and calculates the analytic derivative
`3[(1−u)²(P₁−P₀) + 2(1−u)u(P₂−P₁) + u²(P₃−P₂)]`.
The normalized derivative becomes the model-space +Z axis in its orientation matrix. An 18° sinusoidal roll about that axis reveals the two faces without affecting the route or forward direction. The ribbon's own sweep is closed, with its crossing separated in depth. Its varying width and twist produce the two openings, and a slight crown in the surface catches the city lighting. At the same lap duration, advancing uniformly in the route parameter gives approximately 3.730–4.465 m/s. With the distance table, sampled 60 Hz speeds over two laps were 3.998–4.003 m/s.

#### Easing

`smoothstep()` clamps `u` to [0, 1] and computes `s(u) = 3u² − 2u³`. Its derivative `6u − 6u²` evaluates to zero at both `u = 0` and `u = 1`, giving the doors and curtains a soft start and stop. A full door swing reaches 32.5° after 0.70 s. On a target change, `updateDoor()` interpolates from the current angle. `openDoor()` applies the commented `T(p) Ry(θ) T(−p)` transform in each leaf's local frame.

#### Particle system

Each drop starts at basin-local `(0, 0.93, 0)`. Its azimuth is uniform over [0°, 360°), tilt is 8–15° from vertical, launch speed is 5.9–7.2 m/s, and assigned lifetime is 1.10–1.58 s. The seed and staged initial ages reproduce a fully populated plume after **F8**. An expired drop or one that reaches the water at `y = 0.32 m` respawns in the same slot. Width tapers from 0.031 m to 0.015 m in half-width and the tint shifts from pale blue to deeper cyan over the assigned lifetime.

`CourtyardFountain::update()` accumulates `frame.dt` and advances explicit Euler in 1/120 s substeps. With position `p` in metres and velocity `v` in m/s, the acceleration is `a = (0, −9.81, 0) − 0.30v` in m/s². Each step computes `p′ = p + v Δt` and `v′ = v + a Δt`, using the old velocity in both updates. For the requested hand calculation with `Δt = 0.1 s`, start at `p₀ = (0, 0.93, 0)` with `v₀ = (1.2, 6.6, 0)`.

| Step | Acceleration used (m/s²) | Resulting position (m) | Resulting velocity (m/s) |
|---|---|---|---|
| 1 | (−0.36, −11.79, 0) | (0.1200, 1.5900, 0) | (1.16400, 5.42100, 0) |
| 2 | (−0.3492, −11.4363, 0) | (0.2364, 2.1321, 0) | (1.12908, 4.27737, 0) |

#### Tree hierarchy

```text
Plot
└─ Hall     T(0, 0, −25)
   └─ Fixed base    T(−18.4, 0.18, 5.6) · Ry(−12°)
      └─ Trunk      Ry(34° sin(2πt/7))
         └─ Crown   T(p) · Ry(38° sin(2πt/7 − 0.85)) · T(−p)
                     p = (−0.05, 2.8, 0) in tree coordinates
```

The trunk pivots at the fixed base origin. Its transform carries the crown pivot as well as the lower branches. The crown then rotates around its own pivot. The two frames below were taken at 1.75 s and 5.25 s. Their local joint angles are approximately `(+34°, +25.08°)` and `(−34°, −25.08°)`.

### F12 evidence

| Tree at 1.75 s | Tree at 5.25 s |
|---|---|
| ![Tree with the trunk and crown turned toward the lounge](report/phase2-tree-a.jpg) | ![Tree with the trunk and crown turned the other way](report/phase2-tree-b.jpg) |

![Bézier loop in cyan, brown control polygons and handles, and a magenta midpoint marker](report/phase2-route.jpg)

![Fountain plume and basin on the east edge of the entrance court](report/phase2-fountain.jpg)

![Visitor-height view from the street gate with Counterform and the fountain](report/phase2-gate.jpg)

![Counterform beside Unfolding, showing the curved copper and ivory ribbon](report/phase2-sculpture.jpg)

### Validation and contributions

The stock `check team06` and `lint team06` passed. A separate 24-second run with the route guide on and the floor scrolling captured 180 poses, with at most 72,696 vertices and zero outside the plot. It verified that **P** adds and removes the guide and that **F8** restores the displayed geometry. A separate 180-second mixed-step simulation held 192 active drops throughout and measured a maximum drop radius of 2.157 m inside the 2.54 m water surface.

Sadra Shadmehry contributed the original tree, curtains, Backrooms chair, checkerboard floor and entrance animations. Arian Kheirandish directed the courtyard additions and Phase 2 completion, including the kinetic sculpture, fountain placement, and report. [Contributions and sources](#contributions-and-sources)

## Phase 3

### Light the Plot · Afterimage

**Afterimage** opens the gallery after dark. Amber drawn along the main entrance and walkway leads to the Exhibition Hall. A cooler Print Room window exposes the press and proofs, while mint strips identify the Backrooms doorway. Counterform carries a teal lamp that travels around Unfolding. The two ribbons remain visible from the street, and the amber fountain spotlight gives the ceramic and polished finishes a shared pool of light.

```sh
python3 tools/citylab.py run team06 --time 20:30
python3 tools/citylab.py check team06
python3 tools/citylab.py pack team06 --phase 3
```

| Key | Action |
|---|---|
| **N** | Display sampled vertex normals as turquoise lines on the handmade meshes. |
| **B** | Switch the entrance canopy between per-vertex smooth normals and per-triangle face normals. |
| **M** | Switch limestone paving between trilinear mipmaps and linear minification of the base image. |
| **I** | Toggle ambient RGB on the gallery's lights for the comparison. The city lighting still runs. |
| **V** | Show the magenta Bézier midpoint and the projected roof-corner markers. |
| **1**, **2**, **3** | Change the courtyard spotlight direction, cutoff and exponent, respectively. |
| **O**, **P**, **F8** | Hold the entry doors open, toggle the Bézier route guide, or reset the animations and study controls. |
| **F6**, **F7**, **F12** | Pause the city clock, advance it by an hour, or save a CityLab screenshot. |

### Required minimums

| Brief requirement | Team 06 implementation |
|---|---|
| Unit outward normals and a key to inspect them | **N** uses the actual normals and vertices emitted by the authored geometry. Hard edges use separate face normals. Curves use geometric derivatives or averaged profile tangents. [MeshNormals.cpp](src/MeshNormals.cpp), [GalleryGeometry.cpp](src/GalleryGeometry.cpp), [SurrealInterior.cpp](src/SurrealInterior.cpp), [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp), [MirrorSculpture.cpp](src/MirrorSculpture.cpp) |
| Revolution with ≥5 profile points and ≥16 slices. Bicubic patch at ≥10 × 10 with smooth vertex normals. | The basin rim uses 11 profile points, 48 angular divisions and exact seam reuse. The hall entrance canopy uses two joined 12 × 12 bicubic patches with analytic vertex normals. [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp), [EntranceAwning.cpp](src/EntranceAwning.cpp) |
| Day and night light counts, at least one moving light, and at least one attenuated point light | Four positional lights, including Counterform's moving light. The checker sees zero local lights by day and four at night. [GalleryLighting.cpp](src/GalleryLighting.cpp), [MyZone.cpp](src/MyZone.cpp) |
| Explicit ambient, diffuse and specular per light | Each lamp has independently specified RGB components, with nonzero ambient values below its diffuse values. The show fades with `Frame::daylight`. [GalleryLighting.cpp](src/GalleryLighting.cpp) |
| Readable night route to ≥2 buildings, visible landmark, a pool of point light, and ≥3 emissive surfaces | Visitor-height gate view shows the paths, Exhibition Hall, Print Room and Unfolding. Hall jambs, the Print Room lamps, Backrooms doorway, paving studs and moving lens emit after dusk. The 10 × 7.5 m fountain receiver places a vertex at most 0.46 m apart per grid axis. [GalleryLighting.cpp](src/GalleryLighting.cpp), [MyZone.cpp](src/MyZone.cpp) |
| Matte, semi-gloss, polished and emissive materials | The fountain court groups matte basalt and limestone, glazed mosaic and polished water or metal under the same lamp. See the material table. [GalleryLighting.h](src/GalleryLighting.h), [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp) |
| Day shadows from ≥3 objects including ≥2 buildings. Point-light and moving shadows. | All three buildings and the moving Counterform cast projected sun shadows. The bollard beside the fountain casts a divergent shadow from the courtyard lamp. [GalleryShadows.cpp](src/GalleryShadows.cpp) |
| ≥4 texture images on ≥4 surfaces, a real-scale repeat, mipmaps, and texture on a required curved surface | Eight distinct images on eight surfaces. The ninth texture object uploads a second copy of the limestone image for the filter study. Both required curved surfaces are textured. [Texture table](#textures) |
| Existing structures, animations and exterior collisions | The Exhibition Hall, Print Room and Backrooms remain walkable from their existing entrances, and the fixed walls retain colliders. Glazed Print Room window bays now have a continuous collider. Counterform and the fountain remain visible at the gate. The doors, curtains, tree, checkerboard and Backrooms chair retain their Phase 2 behavior. [MyZone.cpp](src/MyZone.cpp), [CourtyardAnimation.cpp](src/CourtyardAnimation.cpp) |

### Lights

Positions are in plot-local metres. Each row uses constant attenuation `Kc = 1`. Multiply ambient, diffuse and specular RGB by `f = 1 − smoothstep(0.10, 0.52, frame.daylight)`. The lamps are enabled when `f > 0` and reach full output at daylight ≤ 0.10. In the **I** study, only the four local ambient RGB values go to zero.

| ID and role | Type and position | Ambient RGB | Diffuse RGB | Specular RGB | Kc, Kl, Kq | Half intensity |
|---|---|---|---|---|---|---|
| 1 · Hall entrance | Warm point, (0, 4.65, −8.00) | (.18, .10, .055) | (1, .73, .45) | (1, .82, .56) | (1, .035, .003) | 13.33 m |
| 2 · Print Room | Cool-white point, (−27.60, 4.10, 14.50) | (.085, .105, .11) | (.72, .88, .94) | (.80, .91, 1) | (1, .045, .004) | 11.16 m |
| 3 · Fountain court | Amber spotlight from (6.50, 4.60, 42.00) toward (9.30, 0, 42.35) | (.12, .077, .035) | (1, .80, .55) | (1, .91, .73) | (1, .040, .006) | 10.00 m on axis |
| 4 · Counterform | Teal point at the ribbon's mounted lens, with the same translation, tangent frame and roll as the sculpture | (.035, .078, .084) | (.31, .82, .94) | (.42, .93, 1) | (1, .025, .005) | 11.86 m |

For light 3, `1 / (1 + .040d + .006d²) = .5` gives `.006d² + .040d = 1`, with positive root 10 m. The other roots use their row's coefficients. The sculpture lamp position is `poseMatrix() · vec4(lampSocket(),1)` each frame. The socket lies 0.22 m below a sample on the back of the ribbon and connects via a small bracket. The fixed-function spotlight is scoped to the fountain court receiver, basin, pier and drops.

### Materials

The ambient and diffuse coefficients in the table are tracked by `GL_COLOR_MATERIAL`. With a texture bound, the evaluated lighting is then multiplied by the sampled image. A material that uses one of the sculpture's existing vertex palettes shows the palette range by reference to its code.

| Finish and parts | Ambient / diffuse RGB | Specular RGB | Emission RGB and shininess |
|---|---|---|---|
| Matte paving | `kPavingTint` (.90, .88, .83) | (0, 0, 0) | 0, 0 |
| Matte basalt pier and mast | `kBasalt` (.21, .23, .26) | (0, 0, 0) | 0, 0 |
| Matte plaster, fabric, planting and other default faces | Named palette colors, including limestone (.90, .82, .66) and the red curtain tones | (0, 0, 0) | 0, 0 |
| Semi-gloss basin mosaic and canopy | (1, 1, 1), with a cooler (.88, .98, 1) canopy underside | `kCeramicHighlight` (.39, .42, .44) | 0, 12 |
| Polished basin water and pier cap | (.10, .35, .42) water and (.86, .83, .76) cap | `kPolishedHighlight` (.91, .93, .97) | 0, 90 |
| Polished Unfolding and hall mirror | Ribbon palette and mirror (.94, .96, 1) | (.91, .78, .57) ribbon and (.98, .98, .98) mirror | 0, 84 ribbon and 104 mirror |
| Painted Counterform and glazed door accents | Counterform copper, rose, enamel and charcoal, plus the teal and glaze door palettes | (.48, .35, .25) ribbon and (.23, .23, .23) doors | 0, 38 ribbon and 18 doors |
| Seat wood, maze wood and fountain drops | Wood frame colors and age-varying blue droplets | (.12, .09, .06) seats, (.12, .12, .12) maze wood, (.52, .65, .70) droplets | 0, 10 seats, 12 maze wood, 60 drops |
| Emissive jambs, studs, ceiling diffusers and moving lens | Amber (1, .56, .25), ivory (.95, .91, .69), and mint (.28, .84, .83) scaled per fixture | (0, 0, 0) | Colored emission fades with `f` and shininess is 0. Jamb emission is tint × (.008 + .76f). The moving lens uses tint × (.008 + .88f). The maze ceiling uses (.56, .60, .32) × (.08 + .92f). |
| Print Room glass | (.40, .66, .61) | (.36, .42, .48) | (.28, .84, .83) × .27f, 12 |

Paving has about 4.29× the basalt's red diffuse coefficient, 3.83× its green and 3.19× its blue. The materials photo shows the dark pier, tiled basin and polished water/cap from one viewpoint. The tiles give a broad luster around the rim, while the water and cap give sharper reflections. Emissive fixtures remain apparent on faces turned away from the lamps.

### Textures

| Image / surface | Dimensions and tile size | Filtering | Source and permissions |
|---|---|---|---|
| Staggered limestone / gate path and forecourt | 512 × 512, 4.8 × 4.8 m repeat, eight 0.60 m slabs per side over a 66 m court | Repeat, linear magnification and trilinear mipmaps. **M** uses a linear base-level copy for comparison | Original, `makePaving()` |
| Woven canopy / hall entrance canopy | 128 × 128, eight repeats along the ~8–9.4 m span, one across the ~2.0–2.3 m depth. `U = 4(h + u), V = v` for half `h = 0, 1` | Repeat and trilinear mipmaps for the fabric weave and continuous join | Original, `makeAwningWeave()` |
| Teal-and-ochre mosaic / fountain rim | 256 × 128, eight repeats around the rim (about 2.1 m per tile image at r = 2.7 m), one across the 1.1183 m profile | Repeat and trilinear mipmaps. The band pattern meets at the angular seam | Original, `makeMosaic()` |
| Diamond wallpaper / Backrooms walls | 128 × 128, 1.25 × 1.25 m repeat | Repeat and trilinear mipmaps for receding passages | Original, `makeBackroomsTexture(0)` |
| Worn carpet / Backrooms floor | 128 × 128, .625 × .625 m repeat | Repeat and trilinear mipmaps for low viewing angles | Original, `makeBackroomsTexture(1)` |
| T-grid / Backrooms ceiling | 128 × 128, 1.10 × 1.10 m repeat | Repeat and trilinear mipmaps for the long ceiling | Original, `makeBackroomsTexture(2)` |
| David Lynch portrait / rear hall frame | 657 × 1024, one 2.631 × 4.10 m image on the frame | Clamp to edge and trilinear mipmaps, to keep frame edges clean and the portrait stable at distance | Alan Light, CC BY 2.0. [Asset credit](assets/README.md) |
| Room environment / mirror sculpture | 512 × 256, one 360° × 180° angular map, so its physical scale depends on the reflected rays | Repeat and trilinear mipmaps. Face-local U unwrap keeps the longitude seam from crossing a polygon. | Original room map incorporating the credited CC BY 2.0 portrait. [Asset credit](assets/README.md) |

Textures are created or loaded through the SDK in `FoldGallery::init()`. The existing mirror is an environment-map approximation from the center of the sculpture. It has no self-reflection, per-vertex parallax correction or live lighting baked into the image.

### Math in code

#### Hand calculation of a face normal and one light

Use a hand-emitted forecourt cell in `pavers()`, at column 11 and row 19 of the 21 × 26 main paving grid. Its near-left corner is `A = (0.797619, .045, −8.692308)`. Its next two vertices are `B = A + (1.595238, 0, 0)` and `C = A + (1.595238, 0, −1.615385)`. Thus `(B−A) × (C−A) = (0, 2.576923, 0)` and the unit normal is `N = (0,1,0)` as submitted to OpenGL.

At full night, light 1 lies at `Q = (0, 4.65, −8)`. The vector `Q−A = (−.797619, 4.605, .692308)` has length 4.724565 m, so `max(N·L,0) = 4.605 / 4.724565 = .974693`, and `a = 1 / (1 + .035d + .003d²) = .811475`. Before sampling the texture, the two RGB contributions of light 1 are

- `a × materialAmbient × lightAmbient = (.131459, .071410, .037044)`.
- `a × max(N·L,0) × materialDiffuse × lightDiffuse = (.711845, .508099, .295416)`.

The matte material has zero specular RGB. Fixed-function lighting accumulates the other sources and clamps the primary color. The limestone texture then modulates that color.

#### Revolution and bicubic canopy

The fountain profile lists `(radius, y)` in metres from the exterior foot toward the inside floor.

```text
(2.62,.05) (2.76,.09) (2.80,.14) (2.80,.36) (2.78,.43) (2.73,.48)
(2.61,.48) (2.56,.45) (2.54,.40) (2.54,.19) (2.45,.14)
```

For each of 48 angular intervals, `P(r,y,θ) = (r cos θ, y, r sin θ)`. Rotate each profile segment's unit `(Δy, −Δr)` perpendicular into 3D, averaging adjacent unit perpendiculars at the 9 interior profile points. There are 528 unique geometric grid points, 539 parameter samples with the seam copy, and 960 triangles or 2,880 submitted corners. The last column takes the same angle and normal as the first, with eight complete U repeats between them. The modeled rim meets the basin's interior below its water surface.

The canopy's master control net is in hall-local metres. Columns progress along U and rows along V.

| V row | U0 | U1 | U2 | U3 |
|---|---|---|---|---|
| 0 | (−4, 5, 15.92) | (−1.4, 5, 15.92) | (1.4, 5, 15.92) | (4, 5, 15.92) |
| 1 | (−4, 5, 16.65) | (−2, 5.3, 16.65) | (2, 5.7, 16.65) | (4, 5, 16.65) |
| 2 | (−4.4, 4.6, 17.30) | (−2, 5.65, 17.55) | (2, 5.95, 17.55) | (4.4, 4.6, 17.30) |
| 3 | (−4.7, 4.5, 17.90) | (−2, 5.9, 18.25) | (2, 5.9, 18.25) | (4.7, 4.5, 17.90) |

At `u = .5`, the Bernstein weights are `(1,3,3,1)/8`. The four weighted row points are `(0, 5, 15.92)`, `(0, 5.375, 16.65)`, `(0, 5.5, 17.4875)` and `(0, 5.55, 18.1625)`. Applying the same weights in V gives `S(.5,.5) = (0, 5.396875, 17.061875)` in hall space, or `(0, 5.396875, −7.938125)` in plot space. The midpoint sphere uses the hand-computed constants. Each half uses a 13 × 13 sample grid, with 288 triangles per side. The top winding gives `normalize(Sv × Su)`. The underside reverses the winding and normal.

For the **C¹ join**, splitting rows at U = .5 by de Casteljau creates left controls `A` and right controls `B`. For each row `j`, `A[j][3] = B[j][0]` and `3(A[j][3]−A[j][2]) = 3(B[j][1]−B[j][0])`. The shared U tangents for the four rows are `(4.05,0,0)`, `(4.5,.15,0)`, `(4.8,.1125,0)` and `(5.025,0,0)`. The two sides use the same seam curve in V, so its V derivatives match along the join as well.

#### Shadows

Use the analytic intersection of each cast ray with the planar receiver `y = .105 m`. For a point `P` and city unit sun vector `s`, the ray is `P − ts`, with `t = (P.y − .105)/s.y`. At night a point lamp `Q` uses ray `P + t(P−Q)`, with `t = (.105−P.y)/(P.y−Q.y)`. The point-light case diverges with height and distance from the lamp.

At 15:00, `frame.sunDirection ≈ (−.623490,.708580,.330416)` on CU-6. For the front-east upper Print Room roof corner `P = (−16.69,4.77,12.42)`, the solar intersection uses `t ≈ 6.58359` and lands at `(−12.5852,.105,10.2447)`. The **V** sphere has this XZ position, with its center lifted .12 m so it reads above the shadow corner.

The shadows use hulls for the three architectural roofs and 56 projected strips sampled from Counterform's own ribbon, transformed by its current pose. The pier uses its box and the courtyard lamp. Polygons clip to the plot boundaries. The planar stencil pass shades overlapping silhouettes once, blends a translucent slate tint onto the visible ground and releases its stencil bit afterward. The receiver sits above the terrain and below the building floors. The roof hulls omit trim and furniture detail, and the planar receiver cannot carry shadows up walls or onto raised platforms. Day shadows fade at low solar elevation and disappear when the sun sets.

#### Transparent Print Room panes and spotlight study

First draw the opaque Print Room, including its furnishings and mullions, into the depth buffer. Then draw the disjoint panes with depth testing on, depth writes off and `GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA`. Foreground mullions can occlude the glass, while the pane blends with the visible press and proofs behind it. The panes share one plane and don't overlap.

The courtyard light's `GL_SPOT_DIRECTION` points toward the basin, `GL_SPOT_CUTOFF` starts at 32°, and `GL_SPOT_EXPONENT` starts at 8. **1** moves the spot down toward its mast, **2** widens the cutoff to 49°, and **3** sets the exponent to zero for a more even pool inside the cone. See the matched photos below.

### Matched views and F12 evidence

All pictures are CityLab F12 captures. The five comparisons keep the camera fixed within each pair. The times in the view labels refer to the CityLab clock.

| Study | First frame | Second frame |
|---|---|---|
| Canopy normals | [Per-face](report/p3-awning-flat.jpg) | [Per-vertex](report/p3-awning-smooth.jpg) |
| Paving at a shallow angle | [Trilinear mipmaps](report/p3-mip-on.jpg) | [Linear base level](report/p3-mip-off.jpg) |
| Gallery lights at 21:00 | [With local ambient](report/p3-ambient-on.jpg) | [Local ambient off](report/p3-ambient-off.jpg) |
| Sun shadow direction | [09:00](report/p3-shadow-am.jpg) | [15:00](report/p3-shadow-pm.jpg) |
| Whole plot | [12:00](report/p3-overview-day.jpg) | [21:00](report/p3-overview-night.jpg) |

![Gallery entrance at night from visitor eye height](report/p3-gate-night.jpg)

| Evidence | Views |
|---|---|
| Geometry and math markers | [Canopy normals](report/p3-normals.jpg), [basin normals](report/p3-basin-normals.jpg), [Bézier midpoint](report/p3-awning-mid.jpg), [projected roof corner](report/p3-shadow-corner.jpg) |
| Counterform's mounted lamp | [First position](report/p3-moving-a.jpg), [second position](report/p3-moving-b.jpg) |
| Moving directional shadow | [First position](report/p3-motion-shadow-a.jpg), [second position](report/p3-motion-shadow-b.jpg) |
| Courtyard materials and point-source shadow | [Matte, glaze and polish](report/p3-materials.jpg), [fountain lamp and pier shadow](report/p3-pool.jpg) |
| Spotlight variations | [Downward direction](report/p3-spot-direction.jpg), [wider cutoff](report/p3-spot-cutoff.jpg), [zero exponent](report/p3-spot-exponent.jpg) |
| Entrances and glazing | [Gate by day](report/p3-gate-day.jpg), [Print Room glazing](report/p3-glass.jpg), [Backrooms entry](report/p3-maze-door.jpg) |

### Verification and contributions

The stock checker and lint pass on macOS with zero failures and zero warnings. The checker records 0 day lights, 4 night lights, 9 texture objects and an open 10 m gate. A separate local capture checked submitted handmade normals for unit length and agreement with polygon winding. Phase 1 and 2 evidence above records the earlier design and animation checks.

- **Arian Kheirandish** directed the Phase 3 submission. His follow-up commit added the initial paving and fountain textures and refined the mirror normals.
- **Sadra Shadmehry** contributed the original surreal exhibits and their Phase 2 movements. His follow-up commit added the initial curved awning, normal display and gallery materials.
- **AI disclosure:** OpenAI Codex (GPT-6) was used to inspect the brief, implement and refine the Phase 3 code and procedural textures, run validation, capture evidence and prepare the written report. The external photograph and licence are documented in [the asset credit](assets/README.md).
