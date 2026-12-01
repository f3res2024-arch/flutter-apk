# NOVA FOOTBALL — Production Blueprint
Version: 0.1 · 2 December 2026

## Product target
A premium, landscape, 3D football game for Android. The target experience is a console-style broadcast presentation and responsive touch controls, not a 2D arcade mock-up or a WebView page.

## Important engineering decision
The current `NOVA_FOOTBALL_Java` folder is a 2D Canvas prototype. It is not the foundation for the requested 3D game and must not be presented as a PES/eFootball-quality build. Java is suitable for Android application shells, but not the best choice for a modern 3D football simulation. The 3D game should use Unreal Engine 5 (preferred for the stated visual target) or a 3D engine with skeletal animation, physics, animation graphs, navigation/AI and Android rendering support. A Java/Kotlin Android shell may be added later if required.

## Visual direction
- Primary: near-black; secondary: electric blue; accents: white and silver.
- Broadcast-style stadium lighting, cinematic player/menu backgrounds, restrained motion and smooth screen transitions.
- Responsive layout for phones and tablets. Gameplay is landscape; menus may adapt to device orientation.
- High-contrast readable HUD, clear iconography and tactile touch controls.

## Functional screens
Every tile is a real navigation action and must open its own screen:
1. Transfers & Contracts
2. Training
3. League
4. Cup
5. Online Match
6. Settings
7. Profile
8. Shop
9. Events
10. Tournament
11. Co-op
12. Penalty Shootout

## Match vertical slice — acceptance criteria
The first genuinely playable 3D milestone is one complete offline match:
- 3D stadium, pitch markings, goals, crowd presentation, broadcast camera and scoreboard.
- Two teams with 11 players each; controllable selected player, pass, through-ball, shoot, sprint, switch-player and tackle.
- Ball movement and collision independent from character animation; friction, bounce, post/crossbar collision and spin/curve.
- Basic goalkeeper state machine: positioning, dive, catch, parry, clearance and one-on-one response.
- Opponent and teammate AI: formation positioning, support runs, pressing, recovery and defensive shape.
- Match clock, score, half-time/full-time, restart and substitution flow.
- Weather presets: clear, cloudy, rain/wet pitch; night/day lighting.
- Touch UI sized for common Android screens and remappable controls.

## Simulation and animation requirements
- Skeletal human characters with locomotion, acceleration/deceleration, turns, sprint, fatigue, kick, first touch, header, tackle, fall, recovery and celebration animation sets.
- Animation blending driven by speed, direction, possession, fatigue and contact.
- Collision/avoidance to prevent players occupying the same space; physical contact must not cause obvious clipping.
- Ball trajectory and player animation are separate systems coordinated by gameplay events.
- Team tactics: 5-3-2 and other formations; Possession Game, Quick Counter, Long Ball Counter, Out Wide and Long Ball; role instructions and in-match formation changes.

## Modes and progression
Authentic Team-style exhibition, Dream-Team-style squad building, friend match, league, cup, custom tournament, co-op, events, training and penalty shootout. Online play requires backend services, matchmaking, authoritative simulation, anti-cheat and network testing; it is not part of the first offline vertical slice.

## Commentary and audio
Original or properly licensed Arabic/English commentary. Event hooks for attack, goal, player name, substitution, foul, save and card. No unlicensed recordings or cloned voices.

## Player likeness and IP
Real names, face scans, club crests, kits, league marks and broadcast assets require the relevant licenses. Until rights are obtained, use original fictional players, fictional clubs and original kits. The engine pipeline must support replacing those assets with licensed content later.

## Production phases
- P0: engine/toolchain decision, Android device performance budget, repository cleanup and asset licensing plan.
- P1: 3D stadium + pitch + camera + lighting + ball physics on Android.
- P2: animated player rig, locomotion and responsive touch controls.
- P3: 11v11 team AI, goalkeeper, match rules and full offline match loop.
- P4: menu navigation and all offline modes, squad management and tactics.
- P5: weather, commentary, replay, polish, device optimization and QA.
- P6: online modes and live operations after the offline simulation is stable.

## Quality gates
A milestone is complete only when it builds as an installable Android package, launches on a physical Android device, and its acceptance criteria are demonstrated in gameplay. A successful CI job or a small APK alone does not prove that the game is complete or visually realistic.

## Current status
The repository contains a small 2D Java Canvas prototype and Android build workflows. This is scaffolding only. No licensed player scans, production-ready 3D character rigs, full 11v11 simulation, online backend, or PES-level visual fidelity are currently present.
