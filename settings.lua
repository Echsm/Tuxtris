
--SCREEN - IMPLIMENTED
SCREEN_WIDTH = 0 --1920
SCREEN_HEIGHT =  0 --1080
FULLSCREEN = false

VSYNC = true; -- NEEDS TO BE IMPLEMENTED


--SOUND - IMPLIMENTED
SFX = true
MUSIC = true
MUSIC_FILES = {
    "assets/sounds/music/cave.mp3",
    "assets/sounds/music/credits.mp3",
    "assets/sounds/music/late_sunset.mp3",
    "assets/sounds/music/midday.mp3",
    "assets/sounds/music/salcon.mp3",
}

-- GAME RULE VARS IMPLEMENTED
SHOW_SHADOW = true
HIGHLIGHT_COL = false
CLEAR_ANIMATIONS = true
QUEUE = true
POCKET = true
LOCK_DELAY_TIME = 0.5
PIECE_GENERATION = 1 -- {RANDOM, SEVENBAG,TGM, TGM2, TGM3}
LOCK_DELAY_SYSTEM = 3 -- {NO_DELAY, GRAVITY, ENTRY_RESET, MOVE_RESET, STEP_RESET}
SOFT_DROP_SPEED = 0.075



--GAME FUNCTIONS

function GRAVITY(level) --IMPLIMENTED
	return 2 / (1 + 2^(0.25 * level));
end

--SCORING AND LEVEL

function POINTS_REQUIRED(level)  --IMPLIMENTED
return 1000 * level
end


POINTS = {  --IMPLIMENTED
    ONE_R = 100,
    TWO_R = 400,
    THREE_R = 900,
    FOUR_R = 1600,
}


--Rotation System IMPLIMENTED

ROTATION_SYSTEM = {
    I={
        POSITION = { --Done
            NORTH = {{1, 0}, {1, 1}, {1, 2}, {1, 3}}, --Positions the piece occupies in a 5x5 kernel
            WEST = {{0, 1}, {1, 1}, {2, 1}, {3, 1}},
            SOUTH = {{2, 0}, {2, 1}, {2, 2}, {2, 3}},
            EAST = {{0, 2}, {1, 2}, {2, 2}, {3, 2}},
        },
        WALLKICKS_R = {
            NORTH = {{ 0, 0}, {-2, 0}, {1, 0}, {-2,-1}, {1,2}},
            WEST = {{ 0, 0}, {1, 0}, {-2, 0}, {1,-2}, {-2,1}},
            SOUTH = {{ 0, 0}, {2, 0}, {-1, 0}, {2,1}, {-1,-2}},
            EAST = {{ 0, 0}, {-1, 0}, {2, 0}, {-1,2}, {2,-1}}
        },
        WALLKICKS_L = {
            NORTH = {{0, 0}, {-1, 0}, {2, 0}, {-1, 2}, {2 ,-1}},
            WEST = {{ 0, 0}, {-2, 0}, {1, 0}, {-2,-1}, {1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {-2, 0}, {1,-2}, {-2,1}},
            EAST = {{ 0, 0}, {2, 0}, {-1, 0}, {2,1}, {-1,-2}}
        },
        INITIAL_POSITION = {3,1}, -- Initial tranlation
    },
    O={
        POSITION = { --Done
            NORTH = {{1, 1}, {1, 2}, {2, 1}, {2, 2}},
            WEST = {{1, 1}, {1, 2}, {2, 1}, {2, 2}},
            SOUTH = {{1, 1}, {1, 2}, {2, 1}, {2, 2}},
            EAST = {{1, 1}, {1, 2}, {2, 1}, {2, 2}},
        },
        WALLKICKS_R = {
            NORTH = {{0,0}},
            WEST = {{0,0}},
            SOUTH = {{0,0}},
            EAST = {{0,0}}
        },
        WALLKICKS_L = {
            NORTH = {{0,0}},
            WEST = {{0,0}},
            SOUTH = {{0,0}},
            EAST = {{0,0}}
        },
        INITIAL_POSITION = {3,1},
    },
    T={
        POSITION = { --Done
            NORTH = {{0, 1}, {1, 0}, {1, 1}, {1, 2}},
            WEST = {{0, 1}, {1, 0}, {1, 1}, {2, 1}},
            SOUTH = {{1, 0}, {1, 1}, {1, 2}, {2, 1}},
            EAST = {{0, 1}, {1, 1}, {1, 2}, {2, 1}},
        },
        WALLKICKS_R = {
            NORTH ={{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        WALLKICKS_L = {
            NORTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        INITIAL_POSITION = {3,2},
    },
    J={
        POSITION = { --Done
            NORTH = {{0, 0}, {1, 0}, {1, 1}, {1, 2}},
            WEST = {{0, 1}, {1, 1}, {2, 0}, {2, 1}},
            SOUTH = {{1, 0}, {1, 1}, {1, 2}, {2, 2}},
            EAST = {{0, 1}, {0, 2}, {1, 1}, {2, 1}},
        },
        WALLKICKS_R = {
            NORTH ={{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        WALLKICKS_L = {
            NORTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        INITIAL_POSITION = {3,2},
    },
    L={
        POSITION = { --Done
            NORTH = {{0, 2}, {1, 0}, {1,1}, {1, 2}},
            WEST = {{0, 0}, {0, 1}, {1, 1}, {2, 1}},
            SOUTH = {{1, 0}, {1, 1}, {1, 2}, {2, 0}},
            EAST = {{0, 1}, {1, 1}, {2, 1}, {2, 2}},
        },
        WALLKICKS_R = {
            NORTH ={{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        WALLKICKS_L = {
            NORTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        INITIAL_POSITION = {3,2},
    },
    S={ --Done
        POSITION = {
            NORTH = {{0, 1}, {0, 2}, {1, 0}, {1, 1}},
            WEST = {{0, 0}, {1, 0}, {1, 1}, {2, 1}},
            SOUTH = {{1, 1}, {1, 2}, {2, 0}, {2, 1}},
            EAST = {{0, 1}, {1, 1}, {1, 2}, {2, 2}},
        },
        WALLKICKS_R = {
            NORTH ={{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        WALLKICKS_L = {
            NORTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        INITIAL_POSITION = {3,2},
    },
    Z={
        POSITION = { --Done
            NORTH = {{0, 0}, {0, 1}, {1, 1}, {1, 2}},
            WEST = {{0, 1}, {1, 0}, {1, 1}, {2, 0}},
            SOUTH = {{1,0}, {1, 1}, {2, 1}, {2, 2}},
            EAST = {{0, 2}, {1, 1}, {1, 2}, {2, 1}},
        },
        WALLKICKS_R = {
            NORTH ={{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        WALLKICKS_L = {
            NORTH = {{ 0, 0}, {1, 0}, {1,1}, { 0,-2}, {1,-2}},
            WEST = {{ 0, 0}, {-1, 0}, {-1,-1}, { 0,2}, {-1,2}},
            SOUTH = {{ 0, 0}, {-1, 0}, {-1,1}, { 0,-2}, {-1,-2}},
            EAST = {{ 0, 0}, {1, 0}, {1,-1}, { 0,2}, {1,2}}
        },
        INITIAL_POSITION = {3,2},
    },
}


--APPEARANCE

BG_IMAGE_FILES = {
"assets/bg/0.glsl",

"assets/bg/1.glsl",
"assets/bg/1.jpeg",
"assets/bg/2.jpeg",
"assets/bg/3.jpeg",
"assets/bg/4.jpeg",
"assets/bg/5.jpeg",
"assets/bg/6.jpeg",
"assets/bg/7.jpeg",
"assets/bg/8.jpeg",
"assets/bg/9.jpeg",
"assets/bg/10.jpeg",
"assets/bg/11.jpeg",
"assets/bg/12.jpeg",
"assets/bg/13.jpeg",
"assets/bg/14.jpeg",
"assets/bg/15.jpeg",
"assets/bg/16.jpeg",
"assets/bg/17.jpeg",
"assets/bg/18.jpeg",
"assets/bg/19.jpeg",
"assets/bg/20.jpeg",
"assets/bg/21.jpeg",
"assets/bg/22.jpeg",
"assets/bg/23.jpeg",
"assets/bg/24.jpeg",
"assets/bg/25.jpeg",
"assets/bg/26.jpeg",
"assets/bg/27.jpeg",
"assets/bg/28.jpeg",
"assets/bg/29.jpeg",
};

COLORS = {
    colorI = {0.0,1.0,1.0},
    colorJ = {0.0,0.0,1.0},
    colorL = {1.0,0.5,0.0},
    colorO = {1.0,1.0,0.0},
    colorS = {0.0,1.0,0.0},
    colorZ = {1.0,0.0,0.0},
    colorT = {1.0,0.0,1.0}
}

