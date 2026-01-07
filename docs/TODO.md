# SAAB - Development Todo List

> Master checklist for building the complete game

---

## Legend

- `[ ]` Not started
- `[~]` In progress
- `[x]` Completed
- `[!]` Blocked / needs decision
- `[-]` Deferred / cut

---

## Phase 0: Project Setup

### 0.1 Repository & Build System
- [ ] Initialize git repository
- [ ] Create .gitignore (build/, .vs/, .vscode/, *.obj, etc.)
- [ ] Create CMakeLists.txt with basic configuration
- [ ] Set up vcpkg or FetchContent for dependencies
- [ ] Configure debug/release build types
- [ ] Set up compile_commands.json for IDE support
- [ ] Create README.md with build instructions
- [ ] Verify build works on target platform (Windows)

### 0.2 Dependencies
- [ ] Integrate SDL3 (windowing, input, audio)
- [ ] Integrate glad (OpenGL loader)
- [ ] Integrate glm (math library)
- [ ] Integrate EnTT (ECS)
- [ ] Integrate Dear ImGui (debug UI)
- [ ] Integrate nlohmann/json (data serialization)
- [ ] Integrate stb_image (texture loading)
- [ ] Verify all dependencies compile and link

### 0.3 Project Structure
- [ ] Create directory structure as per TECHNICAL_SPEC.md
- [ ] Create placeholder files for core modules
- [ ] Set up assets directory structure
- [ ] Create initial data file templates (JSON)

---

## Phase 1: Core Engine

### 1.1 Application Foundation
- [ ] Create Application class (initialization, shutdown)
- [ ] Implement SDL3 window creation
- [ ] Create OpenGL 4.5 context
- [ ] Set up viewport and basic GL state
- [ ] Implement clean shutdown and resource cleanup
- [ ] Add window resize handling
- [ ] Implement fullscreen toggle

### 1.2 Game Loop
- [ ] Implement Timer class (high-resolution timing)
- [ ] Implement fixed timestep loop (60 Hz)
- [ ] Add frame accumulator for determinism
- [ ] Implement interpolation alpha calculation
- [ ] Add frame rate limiter (optional vsync)
- [ ] Create GameLoop class wrapping update/render cycle
- [ ] Verify determinism with test scenarios

### 1.3 Input System
- [ ] Create InputManager class
- [ ] Implement SDL3 event polling
- [ ] Create GameAction enum (abstract inputs)
- [ ] Implement key binding system
- [ ] Track pressed/held/released states
- [ ] Calculate movement direction from WASD
- [ ] Implement mouse position tracking
- [ ] Add screen-to-world mouse conversion
- [ ] Create InputBuffer for buffered inputs
- [ ] Implement input recording (for replays)
- [ ] Add rebindable key configuration
- [ ] Support controller input (gamepad)

### 1.4 Event System
- [ ] Create EventBus class (pub/sub)
- [ ] Define core event types
- [ ] Implement event queue for deferred processing
- [ ] Add typed event dispatching
- [ ] Create common game events (damage, death, etc.)

### 1.5 Asset Management
- [ ] Create AssetManager singleton
- [ ] Implement texture loading (stb_image)
- [ ] Create Texture class with OpenGL handle
- [ ] Implement spritesheet metadata loading
- [ ] Add JSON data file loading
- [ ] Create asset hot-reloading (debug builds)
- [ ] Implement asset path resolution
- [ ] Add asset caching and reference counting

---

## Phase 2: Rendering

### 2.1 Basic Renderer
- [ ] Create Renderer class
- [ ] Implement shader loading and compilation
- [ ] Create basic sprite shader (vertex + fragment)
- [ ] Set up VAO/VBO for sprite quad
- [ ] Implement basic texture binding
- [ ] Add sprite batching for performance
- [ ] Implement alpha blending
- [ ] Create render queue for sorting

### 2.2 Isometric Rendering
- [ ] Implement world-to-screen coordinate conversion
- [ ] Implement screen-to-world coordinate conversion
- [ ] Create isometric tile rendering
- [ ] Add depth sorting (painter's algorithm)
- [ ] Implement sprite Y-sorting for correct overlap
- [ ] Create tile map renderer
- [ ] Add wall occlusion (optional)

### 2.3 Camera System
- [ ] Create Camera class
- [ ] Implement camera position and zoom
- [ ] Add smooth camera follow (lerp)
- [ ] Implement camera bounds/limits
- [ ] Add screen shake effect
- [ ] Create camera lock zones (boss arenas)

### 2.4 Animation System
- [ ] Create AnimationClip data structure
- [ ] Implement AnimationController component
- [ ] Add frame timing based on game ticks
- [ ] Implement animation state machine
- [ ] Add animation blending/transitions
- [ ] Create directional animation selection
- [ ] Implement animation events (callbacks)
- [ ] Add one-shot and looping modes

### 2.5 Visual Effects
- [ ] Create particle system (basic)
- [ ] Implement hit sparks
- [ ] Add blood splatter (toggle option)
- [ ] Create weapon trails
- [ ] Implement screen flash (damage feedback)
- [ ] Add environmental particles (dust, embers)

### 2.6 Lighting (Basic)
- [ ] Implement ambient lighting
- [ ] Create point light sources
- [ ] Add light radius and falloff
- [ ] Implement flickering lights
- [ ] Create darkness/fog of war (optional)

---

## Phase 3: ECS & Core Systems

### 3.1 Entity Component System
- [ ] Set up EnTT registry
- [ ] Define all component structs
- [ ] Create entity factory functions
- [ ] Implement component serialization
- [ ] Add entity debugging/inspection

### 3.2 Transform & Physics
- [ ] Implement Position component
- [ ] Add Velocity component
- [ ] Create movement system
- [ ] Implement basic collision detection (AABB)
- [ ] Add tile-based collision
- [ ] Create collision response (sliding)
- [ ] Implement entity-entity collision
- [ ] Add separation for overlapping entities

### 3.3 State Machines
- [ ] Create generic StateMachine class
- [ ] Implement state transitions
- [ ] Add state duration tracking
- [ ] Create enter/exit callbacks
- [ ] Implement state history (for debugging)

---

## Phase 4: Combat System (CRITICAL PATH)

### 4.1 Stamina System
- [ ] Implement Stamina component
- [ ] Create stamina consumption on actions
- [ ] Implement stamina regeneration
- [ ] Add exhaustion state (0 stamina)
- [ ] Create exhaustion delay before regen
- [ ] Add stamina UI visualization
- [ ] Implement equipment weight effects

### 4.2 Posture System
- [ ] Implement Posture component
- [ ] Create posture damage on attacks
- [ ] Add posture damage on blocked hits
- [ ] Implement posture recovery over time
- [ ] Create stagger state when posture breaks
- [ ] Add stagger duration and recovery
- [ ] Implement posture UI visualization

### 4.3 Attack System
- [ ] Create AttackData structure
- [ ] Implement attack phases (startup/active/recovery)
- [ ] Add attack state tracking
- [ ] Create hitbox activation by frame
- [ ] Implement hit detection (hitbox vs hurtbox)
- [ ] Add multi-hit prevention (per attack)
- [ ] Create attack canceling rules
- [ ] Implement combo system (chained attacks)
- [ ] Add directional attacks

### 4.4 Damage System
- [ ] Implement damage calculation formula
- [ ] Add armor damage reduction
- [ ] Create critical hit system (backstab, counter)
- [ ] Implement damage types (physical, elemental)
- [ ] Add hit stun on damage
- [ ] Create knockback force application
- [ ] Implement hit feedback (screen shake, pause)

### 4.5 Defense System
- [ ] Implement blocking (hold to block)
- [ ] Create block stamina drain
- [ ] Add block angle (front only)
- [ ] Implement parry window (early block)
- [ ] Create parry feedback and reward
- [ ] Add guard break on stamina depletion

### 4.6 Dodge System
- [ ] Implement dodge roll
- [ ] Create i-frame window
- [ ] Add dodge stamina cost
- [ ] Implement dodge recovery
- [ ] Create backstep alternative
- [ ] Add dodge direction from input

### 4.7 Status Effects
- [ ] Create StatusEffect component
- [ ] Implement effect application
- [ ] Add effect duration and ticking
- [ ] Create Bleed effect (DoT, max HP reduction)
- [ ] Implement Poison effect (slow DoT)
- [ ] Add Broken Limb effects (stat penalties)
- [ ] Create Curse effect (halved max HP)
- [ ] Implement Exhaustion effect
- [ ] Add Fear effect (movement restriction)
- [ ] Create status UI indicators

### 4.8 Hitbox Visualization (Debug)
- [ ] Draw hurtboxes (green)
- [ ] Draw active hitboxes (red)
- [ ] Draw block boxes (blue)
- [ ] Show i-frame state
- [ ] Display attack frame data
- [ ] Add hitbox editor tool

---

## Phase 5: Player

### 5.1 Player Entity
- [ ] Create player entity factory
- [ ] Add all required components
- [ ] Implement player tag for identification
- [ ] Set up player-specific collision layer

### 5.2 Player Controller
- [ ] Create PlayerController system
- [ ] Implement 8-direction movement
- [ ] Add movement speed and acceleration
- [ ] Create facing direction from input
- [ ] Handle movement during combat states
- [ ] Implement sprint (stamina drain)

### 5.3 Player Combat
- [ ] Wire up light attack input
- [ ] Wire up heavy attack input
- [ ] Implement attack direction from facing
- [ ] Add dodge input handling
- [ ] Implement block input (hold)
- [ ] Create consumable item use
- [ ] Add weapon switching (if applicable)

### 5.4 Player State Machine
- [ ] Define all player states
- [ ] Implement state transitions
- [ ] Handle input by state
- [ ] Add state-specific animations
- [ ] Create interrupt rules

### 5.5 Player Death
- [ ] Detect HP <= 0
- [ ] Trigger death state
- [ ] Play death animation
- [ ] Disable all input
- [ ] Trigger game over after delay

---

## Phase 6: Enemies

### 6.1 Enemy Base
- [ ] Create enemy entity factory
- [ ] Add enemy tag component
- [ ] Set up enemy-specific collision
- [ ] Implement enemy HP bar display

### 6.2 AI Foundation
- [ ] Create AIController component
- [ ] Implement AI state machine
- [ ] Add detection system (range-based)
- [ ] Create target acquisition
- [ ] Implement pathfinding (simple)
- [ ] Add obstacle avoidance

### 6.3 Enemy Combat AI
- [ ] Create attack decision making
- [ ] Implement attack range checking
- [ ] Add attack cooldowns
- [ ] Create attack pattern selection
- [ ] Implement retreating behavior
- [ ] Add group coordination (basic)

### 6.4 Skeleton Warrior (First Enemy)
- [ ] Create skeleton data definition
- [ ] Implement skeleton sprites/animations
- [ ] Add Horizontal Slash attack
- [ ] Add Overhead Chop attack
- [ ] Add Shield Bash attack
- [ ] Tune attack timings and damage
- [ ] Implement skeleton behavior tree
- [ ] Test and balance skeleton combat

### 6.5 Enemy Telegraphs
- [ ] Create visual wind-up indicators
- [ ] Add audio cues for attacks
- [ ] Implement attack warning particles
- [ ] Create danger zone indicators (AoE)

### 6.6 Enemy Death
- [ ] Implement enemy death state
- [ ] Create death animation
- [ ] Add corpse persistence (timed)
- [ ] Implement loot drop on death
- [ ] Remove from combat tracking

---

## Phase 7: World & Rooms

### 7.1 Tile System
- [ ] Create TileData structure
- [ ] Implement tileset loading
- [ ] Create tile collision mapping
- [ ] Add tile variants
- [ ] Implement auto-tiling (optional)

### 7.2 Room System
- [ ] Create RoomData structure
- [ ] Implement room loading from JSON
- [ ] Create room tile rendering
- [ ] Add room collision generation
- [ ] Implement room entity spawning
- [ ] Create room boundaries

### 7.3 Room Transitions
- [ ] Create Door/Exit components
- [ ] Implement door interaction
- [ ] Add room transition trigger
- [ ] Create fade out/in effect
- [ ] Implement room loading during fade
- [ ] Handle player position on entry
- [ ] Add locked door handling

### 7.4 Encounter System
- [ ] Create EncounterData structure
- [ ] Implement encounter triggers
- [ ] Add door locking on trigger
- [ ] Create enemy wave spawning
- [ ] Track active encounter enemies
- [ ] Detect encounter victory
- [ ] Unlock doors on victory
- [ ] Spawn rewards on victory

### 7.5 Floor 1: The Catacombs
- [ ] Design Floor 1 layout (10 rooms)
- [ ] Create Entrance room
- [ ] Create Antechamber room
- [ ] Create Guard Post room
- [ ] Create Armory room
- [ ] Create Patrol Hall room
- [ ] Create Main Crypt room
- [ ] Create Crypt East room
- [ ] Create Crypt West room
- [ ] Create Bone Workshop room
- [ ] Create Boss Arena room
- [ ] Connect all rooms with doors
- [ ] Place all encounters
- [ ] Add environmental details
- [ ] Test full floor playthrough

---

## Phase 8: Items & Equipment

### 8.1 Item System
- [ ] Create Item base structure
- [ ] Implement item data loading
- [ ] Create item pickup entity
- [ ] Add item collection
- [ ] Implement item dropping

### 8.2 Inventory
- [ ] Create Inventory component
- [ ] Implement inventory capacity
- [ ] Add item stacking (consumables)
- [ ] Create inventory UI
- [ ] Implement item sorting

### 8.3 Equipment
- [ ] Create equipment slot system
- [ ] Implement equip/unequip
- [ ] Add equipment stat bonuses
- [ ] Create equipment UI
- [ ] Implement equipment durability
- [ ] Add durability degradation

### 8.4 Weapons
- [ ] Create WeaponData structure
- [ ] Implement weapon attack sets
- [ ] Add weapon damage scaling
- [ ] Create weapon weight system
- [ ] Implement First Weapon: Iron Greataxe
  - [ ] Light attack (Wide Sweep)
  - [ ] Heavy attack (Overhead Slam)
  - [ ] Sprites and animations
- [ ] Test weapon feel and balance

### 8.5 Armor
- [ ] Create ArmorData structure
- [ ] Implement armor damage reduction
- [ ] Add armor weight/speed penalty
- [ ] Create armor poise values
- [ ] Implement starting armor sets

### 8.6 Consumables
- [ ] Create ConsumableData structure
- [ ] Implement consumable belt (4 slots)
- [ ] Add consumable use animation
- [ ] Create Health Potion
- [ ] Create Stamina Tonic
- [ ] Create Antidote
- [ ] Create Bandage
- [ ] Implement consumable effects

---

## Phase 9: UI

### 9.1 HUD
- [ ] Create HUD layout design
- [ ] Implement HP bar
- [ ] Implement Stamina bar
- [ ] Add Posture indicator (optional)
- [ ] Create consumable belt display
- [ ] Add gold counter
- [ ] Create boss HP bar
- [ ] Implement status effect icons
- [ ] Add equipment durability warning

### 9.2 Menus
- [ ] Create main menu
- [ ] Implement pause menu
- [ ] Create game over screen
- [ ] Add settings menu
- [ ] Create character creation screen
- [ ] Implement inventory screen
- [ ] Create equipment screen
- [ ] Add map screen (optional)

### 9.3 In-Game UI
- [ ] Create damage numbers (optional)
- [ ] Implement interaction prompts
- [ ] Add door/chest interaction UI
- [ ] Create dialogue boxes (NPCs)
- [ ] Implement notification toasts

### 9.4 Debug UI (ImGui)
- [ ] Create performance overlay
- [ ] Implement entity inspector
- [ ] Add combat state viewer
- [ ] Create hitbox visualizer toggle
- [ ] Implement AI state viewer
- [ ] Add room/encounter debugger
- [ ] Create save state tools
- [ ] Implement god mode toggle
- [ ] Add time scale controls

---

## Phase 10: Hub City

### 10.1 Hub Structure
- [ ] Design hub layout
- [ ] Create hub room(s)
- [ ] Implement hub-specific logic
- [ ] Add return from dungeon transition

### 10.2 Blacksmith
- [ ] Create blacksmith NPC
- [ ] Implement repair system
- [ ] Add repair cost calculation
- [ ] Create weapon purchase
- [ ] Implement armor purchase

### 10.3 Apothecary
- [ ] Create apothecary NPC
- [ ] Implement consumable shop
- [ ] Add crafting system (basic)
- [ ] Create recipe learning
- [ ] Implement material consumption

### 10.4 Training Grounds
- [ ] Create training area
- [ ] Implement training dummy
- [ ] Add damage display mode
- [ ] Create move list viewer

### 10.5 Dungeon Gate
- [ ] Create gate interaction
- [ ] Implement depth selection
- [ ] Add confirmation dialogue
- [ ] Create dungeon entry transition

---

## Phase 11: Save System

### 11.1 World State Persistence
- [ ] Create WorldState structure
- [ ] Implement shortcuts tracking
- [ ] Add bosses killed tracking
- [ ] Track chests opened
- [ ] Save recipes learned
- [ ] Track NPC states
- [ ] Implement world state serialization
- [ ] Create world state file I/O

### 11.2 Character Save
- [ ] Create CharacterData structure
- [ ] Implement character serialization
- [ ] Add equipment serialization
- [ ] Save inventory state
- [ ] Track character position
- [ ] Implement save file I/O

### 11.3 Save/Load Flow
- [ ] Implement save on hub entry
- [ ] Add save on rest/checkpoint
- [ ] Create load on game start
- [ ] Handle corrupted saves
- [ ] Implement save file backup

### 11.4 Permadeath
- [ ] Detect player death
- [ ] Update world state
- [ ] Delete character data
- [ ] Keep legacy unlocks
- [ ] Return to main menu

---

## Phase 12: Audio

### 12.1 Audio System
- [ ] Initialize miniaudio/SDL_mixer
- [ ] Create AudioManager class
- [ ] Implement sound loading
- [ ] Add sound playback (one-shot)
- [ ] Create sound pooling
- [ ] Implement volume controls

### 12.2 Sound Effects
- [ ] Add weapon swing sounds
- [ ] Create hit impact sounds
- [ ] Add block/parry sounds
- [ ] Implement footstep sounds
- [ ] Create UI feedback sounds
- [ ] Add ambient sounds
- [ ] Implement enemy sounds (grunts, etc.)

### 12.3 Music
- [ ] Create music loading
- [ ] Implement music looping
- [ ] Add crossfade transitions
- [ ] Create hub music
- [ ] Add dungeon ambient music
- [ ] Implement combat music trigger
- [ ] Create boss music

---

## Phase 13: Boss - Grave Warden

### 13.1 Boss Design
- [ ] Design Grave Warden mechanics
- [ ] Create attack moveset (5+ attacks)
- [ ] Design phase transitions
- [ ] Plan arena mechanics

### 13.2 Boss Implementation
- [ ] Create boss entity
- [ ] Implement boss sprites/animations
- [ ] Add all boss attacks
- [ ] Implement phase changes
- [ ] Create boss AI behavior
- [ ] Add boss telegraphs
- [ ] Implement boss HP bar

### 13.3 Boss Arena
- [ ] Create boss room layout
- [ ] Add arena boundaries
- [ ] Implement door locking
- [ ] Add environmental hazards (optional)

### 13.4 Boss Rewards
- [ ] Create boss death sequence
- [ ] Implement shortcut unlock
- [ ] Add boss loot drop
- [ ] Update world state

---

## Phase 14: Polish & Balance

### 14.1 Combat Feel
- [ ] Tune hit pause (impact frames)
- [ ] Adjust screen shake
- [ ] Balance damage numbers
- [ ] Tune stamina economy
- [ ] Adjust posture values
- [ ] Balance i-frame windows
- [ ] Fine-tune attack timings

### 14.2 Enemy Balance
- [ ] Balance skeleton warrior
- [ ] Tune enemy HP values
- [ ] Adjust enemy damage
- [ ] Balance encounter compositions
- [ ] Test difficulty progression

### 14.3 Item Balance
- [ ] Balance consumable effects
- [ ] Tune equipment stats
- [ ] Adjust durability rates
- [ ] Balance economy (gold)

### 14.4 Bug Fixing
- [ ] Fix collision edge cases
- [ ] Resolve animation glitches
- [ ] Fix UI scaling issues
- [ ] Address performance problems
- [ ] Handle edge case crashes

### 14.5 Quality of Life
- [ ] Add settings persistence
- [ ] Implement key rebinding
- [ ] Add accessibility options
- [ ] Create tutorial hints
- [ ] Add death tip messages

---

## Phase 15: Testing & Validation

### 15.1 Determinism Testing
- [ ] Create replay recording
- [ ] Implement replay playback
- [ ] Verify deterministic outcomes
- [ ] Add regression test suite

### 15.2 Combat Testing
- [ ] Test all attack interactions
- [ ] Verify hitbox accuracy
- [ ] Test stamina edge cases
- [ ] Verify posture system
- [ ] Test status effects

### 15.3 Progression Testing
- [ ] Test full floor run
- [ ] Verify save/load
- [ ] Test permadeath flow
- [ ] Verify shortcut persistence
- [ ] Test legacy unlocks

### 15.4 Performance Testing
- [ ] Profile frame times
- [ ] Optimize hot paths
- [ ] Test memory usage
- [ ] Verify no memory leaks

---

## Phase 16: Future Content (Post-Vertical Slice)

### Floor 2: The Depths
- [ ] Design Floor 2 layout
- [ ] Create new enemy types
- [ ] Design Floor 2 boss
- [ ] Implement new environment

### Floor 3: The Abyss
- [ ] Design Floor 3 layout
- [ ] Create new enemy types
- [ ] Design Floor 3 boss
- [ ] Implement new environment

### Additional Weapons
- [ ] Sword and Shield
- [ ] Spear
- [ ] Dual Daggers
- [ ] War Hammer

### NPC Adventurers
- [ ] Design NPC AI
- [ ] Create NPC encounter types
- [ ] Implement betrayal mechanics
- [ ] Add cooperation option

### Extended Hub
- [ ] Add more NPC services
- [ ] Implement quest system
- [ ] Add more crafting recipes
- [ ] Create storage system

---

## Appendix: Milestone Definitions

### Milestone 1: Tech Demo
**Goal**: Window, input, rendering, movement
- [ ] All Phase 0 complete
- [ ] 1.1-1.5 complete
- [ ] 2.1-2.4 complete
- [ ] 3.1-3.2 complete
- [ ] Player can move in isometric world

### Milestone 2: Combat Prototype
**Goal**: Full combat system, one enemy
- [ ] Phase 4 complete
- [ ] 5.1-5.5 complete
- [ ] 6.1-6.5 complete
- [ ] Player can fight and kill skeleton
- [ ] Player can die

### Milestone 3: Vertical Slice
**Goal**: One complete floor, playable start to finish
- [ ] Phase 7 complete
- [ ] Phase 8 complete
- [ ] Phase 9 complete
- [ ] Phase 11 complete
- [ ] Phase 13 complete
- [ ] Can play Floor 1 from hub to boss

### Milestone 4: Alpha
**Goal**: Feature complete, needs polish
- [ ] All phases complete
- [ ] All core systems working
- [ ] Content for 3 floors
- [ ] Major bugs fixed

### Milestone 5: Release
**Goal**: Polished, shippable game
- [ ] Phase 14 complete
- [ ] Phase 15 complete
- [ ] All known bugs fixed
- [ ] Performance optimized

---

*Last Updated: 2026-01-07*
