//By: pipocalio
//From: https://discord.com/channels/966688863005339708/977225388906381332/1427056101962022942
//Modified by +KZ, added more enums, ids, comments, etc...
#ifndef LEVEL_ENUMS_H
#define LEVEL_ENUMS_H

#include <cstdint>

// Names here are NOT meant to be accurate to character names' here
// I want this to be understandable by anyone reading.

// -------------------------
// Level Types (stagecolor)
// -------------------------

enum class ELevelType : int
{
    OVERWORLD = 1,
    UNDERGROUND = 2,
    SKY = 3,
    CASTLE = 4,
    ICY = 5,
    KAIZO_SYOBON_OVERWORLD_SLIP = 6,
    SA_ALL_STARS_WATER = 10,
};




// -------------------------
// Block Types (ttypes)
// -------------------------

enum class EBlockType : int
{
    // Tiles 0–10 form the base set for a level type.
    // Adding multiples of 30 (up to +90) to these tile IDs switches to the
    // same block style in the next level type.
    // Example: In an overworld level, BRICK + 30 becomes the blue
    // underground version of the bricks.

    SOLID_COLOR = 0,
    BRICK = 1,
    ITEM_BLOCK_COIN = 2,
    ITEM_BLOCK_OPEN = 3,
    HARD_BLOCK = 4,
    GROUND_TOP = 5,
    GROUND_BOTTOM = 6,

    // Has a coin inside
    ITEM_BLOCK_HIDDEN = 7,

    // Only visible in overworld or sky stages
    CLOUD_BLOCK = 8,

    // A literal invisible solid block (not a hidden block)
    INVISIBLE_BLOCK = 9,
    SPIKE = 10,

    //+KZ: This one was probably never intended to be used as a normal block
    // it just happened that you can "hack" the block type to make it choose
    // that sprite instead (and it only works in specific level types).
    //
    // It's also funny that this ID is valid in LegacyStageDate IDs
    TRAMPOLINE_HACK_OVERWORLD = 16,

    // A fake item block that you can't hit
    // (block at the start of 1-1)
    ITEM_BLOCK_DODGE = 100,

    ITEM_BLOCK_ENEMY = 101,      // Item block with a enemy (jien, super jien, burning flower, defrag)
    ITEM_BLOCK_MUSHROOM = 102,   // "Delicious!"
    ITEM_BLOCK_MUSHROOM_2 = 103, // "Not poisonous, but..."
    ITEM_BLOCK_STAR = 104,

    KAIZO_SYOBON_ITEM_BLOCK_105 = 105, //+KZ: from SA:All Stars

    // Invisible item block with infinite poisonous mushrooms
    ITEM_BLOCK_POISON_HIDDEN = 110,
    // Same as above, but already open
    ITEM_BLOCK_POISON_OPEN = 111,

    // Has a ton of coins inside
    ITEM_BLOCK_COINS = 112,
    // Same as above but already open
    ITEM_BLOCK_COINS_OPEN = 113,

    // Item block with a single poisonous mushroom inside
    // +KZ: Used for other traps too
    ITEM_BLOCK_TRAP_HIDDEN = 114,

    // Crumbles when stood on
    BRICK_BRITTLE = 115,
    ITEM_BLOCK_PSWITCH = 116,

    NOTE_BLOCK = 117,

    // Will push the player to its side when landed on
    PUSH_BLOCK = 118,
    TRAMPOLINE = 120,

    // will grow firebars when hit
    FIREBAR_GROW = 124,

    // Toggle blocks 
    // They're the same since game updates based on stageonoff
    ON_BLOCK = 130,
    OFF_BLOCK = 131,

    // Alias for clarity
    ON_OFF_BLOCK = OFF_BLOCK,

    SWORD = 140,
    BRIDGE_ROPE = 141,
    MELON = 142,

    // Hitting this will display the test message (id 0)
    MESSAGE_BLOCK = 300,
    MESSAGE_BLOCK_BREAKABLE = 301,
    PSWITCH = 400,
    COIN = 800,

    //end of legacy blocks

    //Syobon Action 3
    SA3_GRAY_SPIKE_LEFT,
    SA3_GRAY_SPIKE_RIGHT,
    SA3_WHITE_SPIKE_DOWN,
    SA3_WHITE_SPIKE_UP,
    SA3_BRICK_BRITTLE, //requires player Y speed
    SA3_ITEM_BLOCK_OPEN_OVERWORLD,
    SA3_WATER_PLANT,

    //+KZ
    SYOBONKZ_HIDDEN_BLOCK,
};




// -------------------------
// Enemy Types (atypes)
// -------------------------

enum class EEnemyType : int
{
    JIEN = 0,
    SHELL_JIEN = 1,  // こうらの敵 (Shell enemy)
    SHELL = 2, // こうら (Shell)
    ARAMAKI = 3, // あらまき (Aramaki)
    SUPER_JIEN = 4, // スーパージエン (Super Jien)
    KUMA = 5, // クマー (Kuma)
    DEFRAG = 6, // デフラグさん (Defrag-san)
    CANNON_JIEN = 7, // ジエン大砲 (Jien Cannon)
    SUPER_BOON = 8, // スーパーブーン (Super Boon)
    
    MAGMA = 9, // ファイアー玉 (Fireball)
    FLAME = 10, // ファイアー (Fire)

    MOLALLA = 30, // モララー (Morarā) or ボス (Boss) //+KZ: also known as Moralar, Molalla

    KUKKURU = 31, // クックル (Kukkuru)

    // ID exists in the code but doesn't do anything??
    //+KZ: probably it was intended to be ENTRANCE_VERTICAL_PIPE_HEAD (object 50),
    // since ObjectCount increments after using this in the original stagep() code
    UNKNOWN_ID_50 = 50,

    LASER = 79, // レーザー (Laser)
    
    EVIL_CLOUD = 80, // 雲の敵 (Enemy of the Clouds) or 雲 (Cloud)
    EVIL_CLOUD_TOUCHED = 81, // ステルス雲 (Stealth cloud)

    SPIKY_BLOCK = 82, // ブロックもどき (Block lookalike)
    SPIKY_BLOCK_TOUCHED = 83,
    LAVA_FROM_PIPE = 84,

    FAKE_POLE = 85, // 偽ポール (Fake Pole)

    // falls and breaks blocks below
    NYASSUN = 86, // ニャッスン (Nyassun)

    FIREBAR_CLOCKWISE = 87, // ファイアバー (Fire Bar)
    FIREBAR_COUNTERCLOCKWISE = 88,

    BIG_JIEN = 90,
    MUSHROOM = 100, // おいしいキノコ (Delicious mushrooms)
    BURNING_FLOWER = 101,
    MUSHROOM_POISONOUS = 102, // 毒キノコ (Poisonous mushrooms)

    // green "?" ball
    MYSTERY_BALL = 105, //?ボール (? Ball)

    BAD_STAR = 110, // 悪スター (Bad Star)

    NORMAL_BOON = 151, // ノーマルブーン (Normal Boon) //+KZ: SUPER_BOON but without cape

    // The same as BALL but goes
    // right through the floor??
    JIEN_NO_COLLISION = 200, //+KZ: unused

    //end of legacy enemy types
    //types below were added in SyobonKZ
    //must NOT be created with a Legacy function or you may get
    //memory access bugs
    LAST_LEGACY_ENEMY = JIEN_NO_COLLISION,

    // -------------------------
    // Syobon Action 3 EnemyTypes
    // -------------------------

    SA3_BIG_MUSHROOM_FALLING,
    SA3_BIG_CANNON_JIEN,
    SA3_SHARK,
    SA3_BIG_STONE,
    SA3_JUMPSCARE_PLANT,
    SA3_FLYING_SHELL_JIEN,
};




// -------------------------
// Decoration Types (ntypes)
// -------------------------

enum class EBackgroundType : int
{
    HILL = 0,
    GRASS = 1,
    CLOUD = 2,
    CASTLE = 3,
    CLOUD_SMALL = 4,
    TREE = 5, //unused
    LAVA = 6,

    CHECKPOINT_HACK = 20, //+KZ: checkpoint sprite is loaded in ID 20 of the same backgrounds array, does not seem intended to be used like this

    UNKNOWN_UNUSED_30 = 30, //+KZ: there is a graphic loaded for ID 30 in loadg.cpp, but is not used anywhere and the sprite just does not exist

    TEXT_51 = 100,
    TEXT_GAME_CLEAR = 101,
    TEXT_THANKS_FOR_PLAYING = 102,

    SA3_FAKE_GROUND_TOP,
};




// -------------------------
// Platform types (srsp)
// -------------------------

enum class ELiftType : int
{
    YELLOW = 0,
    BREAKING = 1,

    // pushes you off when stood on
    PUSH_LEFT = 2,
    PUSH_RIGHT = 3,

    PILLAR = 10,

    // Will start falling as soon as you get close to it
    PILLAR_FALL = 11,

    PILLAR_BOUNCY = 12,
    KAIZO_SYOBON_UNKNOWN_13 = 13, //+KZ: from SA:All Stars, works like PILLAR_FALL???
    PILLAR_BRICKS = 15,

    GRAY = 21,

};




// -------------------------
// object types (stypes)
// -------------------------

enum class EObjectType : int
{
    GREEN_OUTLINE_PIPE_PART = 0, //+KZ: used in 2-2 and 2-4 as the body of the exit pipes
    BLACK_OUTLINE_PIPE_PART = 1,
    VERTICAL_PIPE_BODY = 2,
    HORIZONTAL_PIPE_BODY = 5,

    // +KZ: You can go inside the pipe
    ENTRANCE_HORIZONTAL_PIPE_HEAD = 40,
    ENTRANCE_VERTICAL_PIPE_HEAD = 50,

    // Falling brick ceiling
    FALLING_BLOCKS = 51,
    FALLING_FLOOR = 52,

    TRIGGERS_START = 100, //+KZ: TrapDisplay shows traps with types from 100 to 299
    TRIGGERS_END = 299,

    TRIGGER_ARAMAKI_UP = 100,
    TRIGGER_ARAMAKI_DOWN = 101,
    TRIGGER_GENERIC_1 = 102,
    TRIGGER_LASER = 103,
    // 1-3 and 2-4 multi laser trap
    TRIGGER_MULTI_LASER = 104,
    // This is what makes the brick platform split in 1-4
    TRIGGER_PLATFORM_SPLIT = 105,

    // Makes lava come out of the pipe in 1-2
    LAVA_SPAWNER = 180,

    CASTLE_BRICKS = 200,

    GOAL_POLE = 300,

    CHECKPOINT = 500,

    LAST_LEGACY_OBJECT = CHECKPOINT,

    //SyobonKZ
    GOAL_CASTLE,

    //Syobon Action 3
    SA3_FAKE_PIPE_BODY,
    SA3_FALLING_FLOOR, //requires player vel y > 0 to activate
    SA3_UNTOUCHABLE_FALLING_FLOOR, //player cant reach this floor

    SA3_TRIGGER_START,
    SA3_TRIGGER_FAST_ARAMAKI_UP = SA3_TRIGGER_START,
    SA3_TRIGGER_BIG_MUSHROOM_FALL,
    SA3_TRIGGER_SPIKES_LEVEL_1_1,
    SA3_TRIGGER_BIG_STONE_BALL_LEVEL_1_1,
    SA3_TRIGGER_STONE_BALL_WALL_LEVEL_1_1,
    SA3_TRIGGER_END,
};

///********************************************///
/// Enums added by +KZ:
///********************************************///

//less "0 and 1" confusion
enum ELookingDirection : int
{
    LOOKING_LEFT = 0,
    LOOKING_RIGHT = 1,
};

enum ELegacyStageDate : uint8_t
{
    //only IDs from 1 to 255 (unsigned char)
    //many IDs were not even used though and many things are missing
    //i would not recommend using that LegacyStageDate thing to mod this game
    NONE = 0,

    //1-19 are Blocks
    //this list does not match EBlockType enum!
    BRICK = 1,
    ITEM_BLOCK_COIN = 2,
    ITEM_BLOCK_OPEN = 3,
    HARD_BLOCK = 4,
    GROUND_TOP = 5,
    GROUND_BOTTOM = 6,
    ITEM_BLOCK_HIDDEN = 7, // Has a coin inside
    CLOUD_BLOCK = 8, // Only visible in overworld or sky stages
    COIN = 9, //9 makes a coin in LegacyStageDate!!
    SPIKE = 10,
    TRAMPOLINE_HACK_OVERWORLD = 16, // A trampoline that you can't interact with

    BLOCKS_END = 19,
    //20-29 makes Lifts
    //however it does not set a type listed in this file,
    //but it sets srtype to 0...

    //30 is a Checkpoint
    CHECKPOINT = 30,

    //Pipes... does not seem to be used as their name indicate
    VERTICAL_PIPE_HEAD = 40, //40 is the Vertical pipe head
    VERTICAL_PIPE_BODY = 41, //41 is the Vertical pipe body
    HORIZONTAL_PIPE_HEAD = 43, //43 is the Horizontal pipe head
    HORIZONTAL_PIPE_BODY = 44, //44 is the Horizontal pipe body

    // Chiku(?): "これなぜかバグの原因ｗ (For some reason, this is the cause of the bug lol)"
    // what
    // 50-79 will create enemies/entities
    // the enemy will have type ID minus 50 from this list
    // check stage() function
    JIEN = 50,
    SHELL_JIEN = 51, // こうらの敵 (Shell enemy)
    SHELL = 52, // こうら (Shell)
    ARAMAKI = 53, // あらまき (Aramaki)
    SUPER_JIEN = 54, // スーパージエン (Super Jien)
    KUMA = 55, // クマー (Kuma)
    DEFRAG = 56, // デフラグさん (Defrag-san)
    CANNON_JIEN = 57, // ジエン大砲 (Jien Cannon)
    SUPER_BOON = 58, // スーパーブーン (Super Boon)
    MAGMA = 59, // ファイアー玉 (Fireball)
    FLAME = 60, // ファイアー (Fire)

    ENEMIES_END = 79,
    //80-89 will make background decorations
    //it will be ID - 80
    HILL = 80,
    GRASS = 81,
    CLOUD = 82,
    CASTLE = 83,
    CLOUD_SMALL = 84,
    TREE = 85,
    LAVA = 86,

    BACKGROUNDS_END = 89,
    //99 is the finish pole
    GOAL_POLE = 99,

    //and... these were all the ids used in LegacyStageDate...
    //the following IDs are used but they are useless or
    //its purpose is unknown

    STAGEDATE_97 = 97,
    STAGEDATE_98 = 98,
};

enum class EEffectType : int
{
    COIN = 0,
    BLOCK_FRAGMENT = 1, //color depends on LevelType
    LIFT_FRAGMENT_LEFT = 2,
    LIFT_FRAGMENT_RIGHT = 3,
    GOAL_POLE = 4,

    //Syobon Action 3
    SA3_MUSHROOM,
};

// @note FIREBAR_CLOCKWISE and FIREBAR_COUNTERCLOCKWISE uses EnemySubType as their length
enum class EEnemySubType : int
{
    NONE = 0, //"none" wildcard for most enemy types

    JIEN_NORMAL = 0,
    JIEN_UNSTOMPABLE = 1,

    SHELL_STAY = 0,
    SHELL_MOVING,
    SHELL_MOVING_2, //unknown purpose

    ARAMAKI_UP = 0,
    ARAMAKI_DOWN,
    ARAMAKI_SYOBONKZ_VERTICAL,

    SUPER_JIEN_NORMAL = 0,
    SUPER_JIEN_JUMPER = 1,
    SUPER_JIEN_SA3_HIDE_SPIKES,

    DEFRAG_NORMAL = 0,
    DEFRAG_GRAB_POLE,

    CANNON_JIEN_NORMAL = 0,
    CANNON_JIEN_BACKWARDS,
    CANNON_JIEN_UPWARDS,
    CANNON_JIEN_DOWNWARDS,
    CANNON_JIEN_SA3_GIANT, //Syobon Action 3 Level 2 giant cannon jien

    FLAME_NORMAL = 0,
    FLAME_BACKWARDS,

    MOLALLA_ALIVE = 0,
    MOLALLA_DEAD,

    LASER_HORIZONTAL = 0,
    LASER_10_DEGREE_UP,
    LASER_10_DEGREE_DOWN,
    LASER_33_DEGREE_UP,
    LASER_33_DEGREE_DOWN,

    FAKE_POLE_STAY = 0,
    FAKE_POLE_TALKING = 1,
    FAKE_POLE_MOVE = 5,

    MUSHROOM_DELICIOUS = 0,
    MUSHROOM_NOT_POISONOUS = 1,
    MUSHROOM_GROW = 2,
    MUSHROOM_SA3_1UP,

    MUSHROOM_POISONOUS_FASTER = 1,

    MYSTERY_BALL_LEVEL_1_2 = 0,
    MYSTERY_BALL_LEVEL_1_3,

    EVIL_CLOUD_NORMAL = 0,
    EVIL_CLOUD_HIDDEN = 1,

    SPIKY_BLOCK_GROUND_TOP = 0,
    SPIKY_BLOCK_HARD_BLOCK,
    SPIKY_BLOCK_MESSAGE_BLOCK,

    SPIKY_BLOCK_TOUCHED_GROUND_TOP = 0,
    SPIKY_BLOCK_TOUCHED_HARD_BLOCK,

    UNKNOWN_ID_50_1 = 1,

    //Added in SyobonKZ
    SHELL_JIEN_NORMAL = 0, //normal shobon no action shelled jien
    SHELL_JIEN_INSTANT_KICK = 1, //Syobon Action 3 cutscene
};

enum class EBlockSubType : int
{
    NONE = 0, //"none" wildcard for most block types

    ITEM_BLOCK_UNKNOWN_10 = 10, //unknown purpose

    ITEM_BLOCK_DODGE_VERTICAL = 0,
    ITEM_BLOCK_DODGE_HORIZONTAL = 1, //unused, but may appear in random mode

    ITEM_BLOCK_ENEMY_JIEN_NORMAL = 0,
    ITEM_BLOCK_ENEMY_SUPER_JIEN_NORMAL = 1,
    ITEM_BLOCK_ENEMY_BURNING_FLOWER = 3,
    ITEM_BLOCK_ENEMY_DEFRAG_NORMAL = 4,
    ITEM_BLOCK_ENEMY_BURNING_FLOWER_10 = 10, //unused, same as ITEM_BLOCK_ENEMY_BURNING_FLOWER
    ITEM_BLOCK_ENEMY_SAJAM_JIEN_NORMAL_BELOW, //+KZ: for Syobon Action JAM

    ITEM_BLOCK_MUSHROOM_DELICIOUS = 0,
    ITEM_BLOCK_MUSHROOM_GROW = 2,
    ITEM_BLOCK_MUSHROOM_POISONOUS_FASTER = 3,
    ITEM_BLOCK_MUSHROOM_SA3_TRAP = 4, //added in SA:All Stars for SA3 for big mushroom trap

    ITEM_BLOCK_STAR_BRICK = 0,
    ITEM_BLOCK_STAR_NORMAL = 1,

    ITEM_BLOCK_HIDDEN_NORMAL = 0,
    ITEM_BLOCK_HIDDEN_SA3_NO_SHELL,

    ITEM_BLOCK_TRAP_HIDDEN_NORMAL = 0,
    ITEM_BLOCK_TRAP_HIDDEN_VISIBLE = 1,
    ITEM_BLOCK_TRAP_HIDDEN_BRITTLE = 2,
    ITEM_BLOCK_TRAP_HIDDEN_FIREBAR_SWITCH = 10,
    ITEM_BLOCK_TRAP_HIDDEN_SA3_1UP,

    BRICK_BRITTLE_ITEM_BLOCK_OPEN = 0,
    BRICK_BRITTLE_BRICK = 1,
    BRICK_BRITTLE_BRICK_3 = 3, //same as BRICK_BRITTLE_BRICK
    BRICK_BRITTLE_SA3_GROUND_TOP, //for Syobon Action 3
    BRICK_BRITTLE_SA3_GROUND_BOTTOM, //for Syobon Action 3

    ON_BLOCK_LOCKED = 1, //can not be disabled
    ON_BLOCK_UNLOCKED = 2,

    OFF_BLOCK_FIREBARS = 1,
    OFF_BLOCK_LOCKED = 2, //can not be enabled

    NOTE_BLOCK_RED_HIDDEN = 0,
    NOTE_BLOCK_RED_VISIBLE = 1,
    NOTE_BLOCK_WHITE_HIDDEN = 2,
    NOTE_BLOCK_WHITE_VISIBLE = 3,

    TRAMPOLINE_VISIBLE = 0,
    TRAMPOLINE_HIDDEN = 1, //unused, but may appear in random mode
    TRAMPOLINE_VISIBLE_3 = 3, //same as TRAMPOLINE_VISIBLE
    //Added in SyobonKZ
    TRAMPOLINE_SYOBONKZ_STRONG, //+KZ: to replicate some SA3 parts, but wont kill the player

    //triggers text box for specific levels...
    //had a lot of magic numbers
    //named by World_Level_Section(_Number)
    MESSAGE_BLOCK_1_2_0 = 1,
    MESSAGE_BLOCK_1_3_0_1 = 2,
    MESSAGE_BLOCK_1_3_5 = 3,
    MESSAGE_BLOCK_1_3_0_2 = 4,
    MESSAGE_BLOCK_1_4_0 = 5,
    MESSAGE_BLOCK_2_1_0_1 = 6,
    MESSAGE_BLOCK_2_1_0_2 = 7,
    MESSAGE_BLOCK_2_3_0 = 8,
    MESSAGE_BLOCK_2_4_2 = 9,
    MESSAGE_BLOCK_3_1_0 = 10,
    MESSAGE_BLOCK_1_3_0_3 = 80, //appears after mystery ball is taken

    //Kaizo Syobon
    MESSAGE_BLOCK_KAIZO_SYOBON_1 = 12,
    MESSAGE_BLOCK_KAIZO_SYOBON_2 = 17,
    MESSAGE_BLOCK_KAIZO_SYOBON_3 = 13,
    MESSAGE_BLOCK_KAIZO_SYOBON_4 = 14,
    MESSAGE_BLOCK_KAIZO_SYOBON_5 = 15,
    MESSAGE_BLOCK_KAIZO_SYOBON_6 = 16,

    MESSAGE_BLOCK_MAX = 100, //seems to be a "MAX" ids value

    //animation after firing laser in 1-3
    MESSAGE_BLOCK_1_3_0_4_WAIT_START = 500,
    MESSAGE_BLOCK_1_3_0_4_WAIT_END = 540,
    MESSAGE_BLOCK_1_3_0_4_SHOW_MESSAGE = 541,
    
    //+KZ
    SYOBONKZ_HIDDEN_BLOCK_SPIKE_DOWN = 0,

    CLOUD_BLOCK_NORMAL = 0,
    CLOUD_BLOCK_SYOBONKZ_EYES_OPEN = 1, //for better graphics (sprite was not used in original games)
};

enum class EObjectSubType : int
{
    NONE = 0, //"none" wildcard for most ground types

    //these seems to be very level specific
    FALLING_BLOCKS_OVERWORLD_BRICK = 0,
    FALLING_BLOCKS_UNDERGROUND_BRICK,
    FALLING_BLOCKS_UNDERGROUND_BRICK_LEVEL_1_2, //1-2 third falling blocks
    FALLING_BLOCKS_CASTLE_GROUND_TOP,
    FALLING_BLOCKS_CASTLE_GROUND_TOP_4, //unused, has different behavior
    FALLING_BLOCKS_CASTLE_GROUND_TOP_X_ONLY = 10, //does not draw in Y Size

    FALLING_FLOOR_GROUND_TOP_BOTTOM = 0, //draws GROUND_BOTTOM below, but that is not solid
    FALLING_FLOOR_BRICK = 1,
    FALLING_FLOOR_GROUND_TOP = 2,

    ENTRACE_VERTICAL_PIPE_HEAD_KILL_PLAYER_ROCKET = 0, //1-1 rocket pipe trap
    ENTRACE_VERTICAL_PIPE_HEAD_GO_NEXT_SECTION, //1-2 1-3 pipe entrace from above, go to next section
    ENTRACE_VERTICAL_PIPE_HEAD_KILL_PLAYER_LAVA, //1-2 lava pipe, shows player message 51 on death
    ENTRACE_VERTICAL_PIPE_HEAD_KILL_PLAYER_WARP_ZONE = 5, //1-2 warp zone trap pipe, shows player message 52 on death
    ENTRACE_VERTICAL_PIPE_HEAD_PLUS_10_SECTION, //2-4 go back trap pipe

    ENTRACE_HORIZONTAL_PIPE_HEAD_KILL_PLAYER_CANNON = 0, //1-2 cannon pipe trap
    ENTRACE_HORIZONTAL_PIPE_HEAD_GO_NEXT_SECTION = 2, //1-2 2-4 pipe entrace from left, go to next section
    ENTRACE_HORIZONTAL_PIPE_HEAD_KILL_PLAYER_CANNON_UNUSED = 6, //unused, code is similar to 2-4 go back trap pipe but horizontal and kills the player?

    //Triggers
    TRIGGER_ARAMAKI_UP_NORMAL = 0,
    TRIGGER_ARAMAKI_UP_LEVEL_1_2, //does not appear if the poison mushroom block is open

    TRIGGER_GENERIC_1_SUBTYPE_4_JIENS = 0, //1-1 4 jiens trap
    TRIGGER_GENERIC_1_SUBTYPE_SUPER_JIEN_JUMP, //1-2 super jien jumps from the hole
    TRIGGER_GENERIC_1_SUBTYPE_FIRST_KUMA, //1-2 first kuma appear, will become next type after triggering
    TRIGGER_GENERIC_1_SUBTYPE_ENABLE_SECOND_KUMA, //1-2 enables the second kuma trigger
    TRIGGER_GENERIC_1_SUBTYPE_SECOND_KUMA, //1-2 second kuma appear
    TRIGGER_GENERIC_1_SUBTYPE_WARP_ZONE = 7, //1-2 appears WARP ZONE message
    TRIGGER_GENERIC_1_SUBTYPE_THIRD_KUMA, //1-2 overworld kuma
    TRIGGER_GENERIC_1_SUBTYPE_THREE_ARAMAKIS, //??? is this unused?
    TRIGGER_GENERIC_1_SUBTYPE_ARAMAKI_DOWN, //appears a falling aramaki
    TRIGGER_GENERIC_1_SUBTYPE_SURPRISE_MAGMA = 12, //1-4 surprise magma
    TRIGGER_GENERIC_1_SUBTYPE_SCROLLING_OFF = 20, //turn off scrolling by setting scrollx to 0
    TRIGGER_GENERIC_1_SUBTYPE_CLEAR_GAME = 30, //1-4 finish the game (get the melon)

    TRIGGER_LASER_NORMAL = 0,
    TRIGGER_LASER_LEVEL_1_3, //the laser that appears after hitting the message block

    TRIGGER_MULTI_LASER_ACTIVE = 0, //does not work if subtype is not 0

    TRIGGER_PLATFORM_SPLIT_TIMER_END = 3, //it uses subtype as a timer, in 1-4 it starts on 0

    //Added in SyobonKZ
    GOAL_POLE_LEGACY = 0,
    GOAL_POLE_NEED_CASTLE = 1, //SA3, SA4, SA5....

    GOAL_CASTLE_NORMAL = 0, //SA3, player must be inside the door (after touching goal pole) to finish the level

    //Syobon Action 3
    SA3_FALLING_FLOOR_GROUND_TOP_BOTTOM = 0, //draws GROUND_BOTTOM below, but that is not solid
    SA3_FALLING_FLOOR_BRICK = 1,
    SA3_FALLING_FLOOR_GROUND_TOP = 2,
    SA3_FALLING_FLOOR_GROUND_BOTTOM = 3,

    SA3_UNTOUCHABLE_FALLING_FLOOR_GROUND_TOP_BOTTOM = 0, //draws GROUND_BOTTOM below, but that is not solid
    SA3_UNTOUCHABLE_FALLING_FLOOR_BRICK = 1,
    SA3_UNTOUCHABLE_FALLING_FLOOR_GROUND_TOP = 2,
    SA3_UNTOUCHABLE_FALLING_FLOOR_GROUND_BOTTOM = 3,

    SA3_TRIGGER_FAST_ARAMAKI_UP_1_ARAMAKI = 0,
    SA3_TRIGGER_FAST_ARAMAKI_UP_4_ARAMAKIS = 1,

    SA3_TRIGGER_SPIKES_LEVEL_1_1_WAITING = 0,
    SA3_TRIGGER_SPIKES_LEVEL_1_1_ACTIVE = 1,
    SA3_TRIGGER_SPIKES_LEVEL_1_1_FINISHED = 2,

    SA3_TRIGGER_STONE_BALL_WALL_LEVEL_1_1_WAITING = 0,
    SA3_TRIGGER_STONE_BALL_WALL_LEVEL_1_1_ACTIVE = 1,
    SA3_TRIGGER_STONE_BALL_WALL_LEVEL_1_1_FINISHED = 2,
};

enum class ELiftInteractType : int
{
    NONE = 0,
    TRIGGER_VERTICAL_SPEEDUP = 1, //used in 1-2, touching them will speedup all lifts with LiftTouchSpeedUp set to true (or lifts 10 and 11 in the original game)
    SPIKES_BELOW = 2, // トゲ(下) (Spikes (below)) (unused)
};

enum class ELiftMovementType : int
{
    NONE = 0,
    FALL = 1,
    SA_ALL_STARS_HORIZONTAL_MOVEMENT = 2, //used in some All Stars games
    SA_ALL_STARS_VERTICAL_MOVEMENT = 3, //used in some All Stars games
    HORIZONTAL_MOVEMENT_UNUSED = 4, //unused
    WRAP_VERTICALLY = 5,
    FALL_UNUSED = 6, //unused
    BOUNCY_UNUSED = 7, //unused
};

#endif