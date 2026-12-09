# How to Add a New Level to Vault Heist

This guide explains how to **add** a campaign level while keeping all 20 existing levels. The game currently has four acts, with five levels in each act. Its campaign paths and level counts are managed by `CampaignLevels.h`.

## Example: add Level 4.6 (a sixth level in Act 4)

1. **Create a new JSON file.** Copy an existing Act 4 level with the same challenge type to `levels/act4/level_4_6.json`. **Do not overwrite** `level_4_5.json` or any other existing level.
2. **Configure the new level.** Set a unique `id` (for example, `"4.6"`), a new `title` and `objective`, and appropriate `seed`, `difficulty`, `maxHints`, and challenge-specific fields. Keep `act` as `4`, `structure` as `"MAX_HEAP"`, and use a `challenge` value already supported by the game (for example, `"HEAP_SORT_RACE"`). Copy the complete JSON schema from an existing level of that challenge type; some challenges require additional arrays or settings. Do not add `maxAlarm`: the alarm limit is calculated by the game.
3. **Increase the level count.** In `CampaignLevels.h`, change:

   ```cpp
   const int counts[4] = { 5, 5, 5, 5 };
   ```

   to:

   ```cpp
   const int counts[4] = { 5, 5, 5, 6 };
   ```

   This changes the campaign from 20 to 21 levels. `CampaignLevels::totalLevels()`, `toIndex()`, `fromIndex()`, and `path()` derive their values from these counts. The new file is reached through `levels/act4/level_4_6.json`.
4. **Build and run.** Recompile the C++ game and run it from the project directory so relative paths such as `levels/act4/...` resolve correctly.
5. **Test the addition.** Confirm the level appears in Act 4, loads without JSON errors, can be played and completed, and updates stars, unlocks, and saved progress. Verify that all 20 previous levels still work. Check the level-selection layout if adding more tiles than fit comfortably on screen.

## Adding levels to other acts

Create the next numbered JSON file in the chosen act's folder, then increase only that act's entry in `counts[4]`. For example, a new Level 2.6 needs `levels/act2/level_2_6.json` and counts `{ 5, 6, 5, 5 }`. Do not change the original files.

## Important limitations

- Adding a **new level of an existing challenge type** usually needs a new JSON file and an updated count. Adding a **new challenge type or game mechanic** requires corresponding changes to the level loader, controller, and potentially gameplay UI.
- `LevelLoader.cpp` expects fields such as `id`, `title`, `act`, `structure`, and `challenge`. Reuse the full schema of a working level of the same type rather than guessing its required fields.
- Generated challenges should derive their answers from the generated data structure, not from hard-coded expected answers.
- If a saved game already exists, back it up and verify that its level progress remains correct after changing campaign counts.

## Quick validation checklist

- [ ] A **new** JSON file exists; none of the original 20 was replaced.
- [ ] JSON parses and uses a supported challenge type.
- [ ] `CampaignLevels.h` has the updated count.
- [ ] The new level is selectable, playable, completable, and savable.
- [ ] Existing levels, navigation, and progress still work.
