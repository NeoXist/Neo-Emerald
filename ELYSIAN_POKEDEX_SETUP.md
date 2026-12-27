# Elysian Custom Regional Pokédex Setup

## What Has Been Done

A **custom regional Pokédex** for Elysian Emerald containing exactly **494 Pokémon** from the specified list.

### Files Modified:

1. **`include/constants/pokedex.h`**
   - Added `DEX_MODE_ELYSIAN` to the Pokédex mode enum
   - Added `ELYSIAN_DEX_COUNT` definition (495 including NONE)

2. **`src/data/pokemon/pokedex_orders.h`**
   - Added `gPokedexOrder_Elysian[]` array with all 494 Pokémon in order
   - This defines the exact ordering the custom regional dex uses

3. **`src/pokedex.c`**
   - Updated `sDexModeOptions[]` to include Elysian dex option
   - Updated `sPokedexModes[]` to include all three modes (Hoenn, Elysian, National)
   - Changed default initialization from `DEX_MODE_HOENN` to `DEX_MODE_ELYSIAN`
   - Updated all fallback cases to use Elysian when National Dex is disabled
   - Added support for Elysian dex numbering display
   - Updated dex count handling to support Elysian (495 entries)

4. **`src/pokemon.c`**
   - Added `NationalToElysianOrder()` function to convert National Dex → Elysian Dex numbers

5. **`include/pokemon.h`**
   - Added function declaration for `NationalToElysianOrder()`

6. **`src/strings.c`**
   - Added `gText_DexElysianTitle` = "ELYSIAN DEX"
   - Added `gText_DexElysianDescription` = "ELYSIAN region's POKéDEX"
   - Added `gText_DexElysian` = "ELYSIAN"

7. **`include/strings.h`**
   - Added extern declarations for the new text strings

## How It Works

### In-Game Behavior:

- **Default Pokédex**: Elysian Regional (494 Pokémon)
- **National Dex**: Available after unlocking (contains all Pokémon)
- **Original Hoenn Dex**: Still available for compatibility

Players can switch between dexes using the Pokédex search menu:
- Press SELECT in the Pokédex
- Choose "MODE"
- Select between HOENN DEX / ELYSIAN DEX / NATIONAL DEX

### Default Pokédex at Game Start:

When a new game is started, the Pokédex defaults to **ELYSIAN DEX** and shows only the 494 Pokémon included in the game.

## Remaining Steps (Optional)

### If You Want to Remove the Old Hoenn Dex Option:

1. Change `sPokedexModes[]` in `src/pokedex.c`:
   ```c
   // From:
   static const u8 sPokedexModes[] = {DEX_MODE_HOENN, DEX_MODE_ELYSIAN, DEX_MODE_NATIONAL};

   // To:
   static const u8 sPokedexModes[] = {DEX_MODE_ELYSIAN, DEX_MODE_NATIONAL};
   ```

2. This will give players only two options: Elysian (default) and National

### To Update Pokédex Completion Certificate:

The diploma text references "{STR_VAR_1} POKéDEX". This will automatically show "ELYSIAN POKéDEX" when completed.

## Testing

1. Compile the ROM: `make`
2. Start a new game or load a save
3. Open the Pokédex (after receiving it from the Professor)
4. Press SELECT → Search Menu → MODE
5. You should see three options: HOENN DEX, ELYSIAN DEX (default), NATIONAL DEX
6. Verify only your 494 Pokémon appear in Elysian mode

## Future Updates

If you want to add or remove Pokémon later:

1. Update your Pokémon list
2. Edit the `gPokedexOrder_Elysian[]` array in `src/data/pokemon/pokedex_orders.h`
3. Update `ELYSIAN_DEX_COUNT` in `include/constants/pokedex.h`
4. Recompile

## Post-merge backlog

**After upstream/expansion merge:** Port **overworld encounters** from the merged branch, but gate it behind a **player option** (same pattern as other Elysian QoL toggles — e.g. game options / challenge menu). Do **not** implement before the merge; bring in their implementation first, then add the toggle on top.
