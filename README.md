# MatchStates

A small Unreal Engine C++ prototype for multiplayer match flow and synchronized countdown UI. It demonstrates an authoritative warmup-to-match transition and keeps each player's countdown aligned with server time.

## What the current code does

- `AMS_GameMode` uses Unreal's built-in `WaitingToStart` and `InProgress` match states. After a configurable warmup (default: 10 seconds), the server calls `StartMatch()`.
- `AMS_PlayerController` receives match state changes, requests the current state when joining an active level, and synchronizes its clock with the server through RPCs.
- `AMS_HUD` creates a warmup information widget and a match countdown overlay. The controller updates their countdown text using its estimate of server time.
- `AMS_GameState` exists as a subclass of `AGameState`, but does not yet add custom replicated data.

The configured match duration defaults to 120 seconds. **The provided code does not currently end or restart the match when that timer reaches zero.**

## Architecture

| Class | Responsibility in this prototype |
| --- | --- |
| `AMS_GameMode` | Server-side match start and warmup timing; broadcasts state changes to player controllers. |
| `AMS_GameState` | Placeholder for shared match data; currently has no custom fields or behavior. |
| `AMS_PlayerController` | Client-specific match state, late-join initialization, clock synchronization, and HUD countdown updates. |
| `AMS_HUD` | Creates the warmup and in-match widgets. |

## Repository contents and setup

These files are an **excerpt**, not a standalone Unreal project. Add the source to a C++ Unreal project with the `MatchStates` module name, or adjust the `MATCHSTATES_API` macro and widget include paths to match your module. Set `AMS_GameMode` as the game mode and configure appropriate `PlayerController` and `HUD` classes (or Blueprint subclasses) in your project.

The HUD references `MatchStates/Widgets/PlayerUI.h` and `MatchStates/Widgets/InfoUI.h`. Those widget classes, their assets, and the `.uproject` and build files are **not included** in this excerpt. To run the UI, provide compatible widget classes and assign `CharacterOverlayClass` and `InfoClass` in the HUD defaults. An Unreal Engine version and a packaged build have not been verified from the supplied source alone.

## Next steps for a party game

1. Add Steam session creation, discovery/joining, lobby UI, and host-controlled server travel to the game map.
2. Extend `GameState` with replicated round phase, time, scores, and results; add a custom `PlayerState` for per-player score and elimination state.
3. Implement authoritative round start/end, elimination, results, and transition to the next minigame in `GameMode`.
4. Validate late joins, disconnections, travel, and packaged multiplayer builds with multiple clients.

Steam lobbies, server travel, custom `PlayerState`, scoring, elimination, and multi-round progression are **planned extensions**, not features of the supplied code.
