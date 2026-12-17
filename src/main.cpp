#include <chrono>
#include<cstdio>
#include<array>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <deque>
#include <queue>
#include <algorithm>
#include <epoxy/gl.h>
#include<GLFW/glfw3.h>
#include <random>
#define STB_IMAGE_IMPLEMENTATION
#include<stb/stb_image.h>
#include<stdio.h>
#ifdef FLATPAK
#include <lua.hpp>
#else
#include <lua5.4/lua.hpp>
#endif
#include<miniaudio.h>
#include "loaders.h"
#include<cstring>

class Timer {
    private:
        std::chrono::time_point<std::chrono::high_resolution_clock> starttime;
        std::chrono::time_point<std::chrono::high_resolution_clock> last;
        const char *tname;
        int level = 0;
    public:
        void time(const char *name) {
            const auto end = std::chrono::high_resolution_clock::now();
            const std::chrono::duration<double> diff = end - last;
            last = end;

            //printf("Timer::timer(%s)\t%lfms\n", name, diff.count() * 1000);
        }


        Timer(const char *name, int l) {
            tname = name;
            level = l;
            starttime = std::chrono::high_resolution_clock::now();
            last = starttime;
        }

        ~Timer() {
            const auto end = std::chrono::high_resolution_clock::now();
            const std::chrono::duration<double> diff = end - starttime;

            for (int i = 0; i < level; i++) putchar('\t');
            printf("Timer %s took\t%lfms\n", tname,  1000 * diff.count());
        }

};


std::unordered_map<char, std::vector<char>> font_bitmaps = {
    {'T', {
        7,0,0,0,0,0,0,0,0,0,
        7,7,0,0,0,0,0,0,0,0,
        3,7,0,0,0,0,0,0,0,2,
        3,3,3,1,1,1,1,2,2,2,
        2,2,2,1,1,1,1,3,3,3,
        2,5,0,0,0,0,0,0,0,3,
        5,5,0,0,0,0,0,0,0,0,
        5,0,0,0,0,0,0,0,0,0,
    }},
    {'U', {
        0,6,5,5,1,1,1,1,7,0,
        6,6,6,5,5,3,3,3,7,7,
        0,0,0,0,0,0,0,3,6,7,
        0,0,0,0,0,0,0,0,6,6,
        0,0,0,0,0,0,0,2,6,5,
        5,5,6,6,6,2,2,2,5,5,
        0,5,5,6,1,1,1,1,5,0,
    }},
    {'X', {
        5,5,0,0,0,0,0,0,7,7,
        0,5,5,0,0,0,0,7,7,0,
        0,0,5,5,0,2,2,2,0,0,
        0,0,0,5,5,2,0,0,0,0,
        0,0,0,0,2,5,5,0,0,0,
        0,0,2,2,2,0,5,5,0,0,
        0,7,7,0,0,0,0,5,5,0,
        7,7,0,0,0,0,0,0,5,5,

    }},
    {'R', {
        0,5,1,1,1,1,1,1,1,1,
        5,5,6,6,6,1,1,1,1,0,
        5,0,0,6,3,3,0,0,0,0,
        7,0,0,0,3,5,5,0,0,0,
        7,7,4,4,3,0,5,5,6,0,
        0,7,4,4,0,0,0,6,6,6,
    }},
    {'I', {
        0,0,0,0,0,0,0,0,0,2,
        4,4,0,0,0,7,7,2,2,2,
        4,4,0,0,7,7,1,1,1,1,

    }},
    {'S', {
        0,0,6,0,0,0,0,0,0,0,
        0,6,6,6,0,0,0,0,7,0,
        0,6,0,2,2,0,0,0,7,7,
        6,6,0,0,2,2,0,0,6,7,
        7,6,0,0,2,2,0,0,6,6,
        7,7,0,0,0,2,2,0,6,0,
        0,7,0,0,0,0,6,6,6,0,
        0,0,0,0,0,0,0,6,0,0,
    }},
    {'G', {
        0,0,0,0,2,3,0,0,0,0,
        0,7,2,2,2,3,3,3,5,0,
        7,7,0,0,0,0,0,0,5,5,
        7,0,0,0,0,0,0,0,0,5,
        5,0,0,0,0,0,0,0,0,7,
        5,5,0,0,0,0,0,0,7,7,
        0,5,0,0,0,0,0,3,7,0,
        0,0,0,0,0,0,0,3,3,3,
    }},
    {'A', {
        0,0,0,0,0,0,0,0,4,4,
        0,0,5,5,1,1,1,1,4,4,
        0,5,5,0,0,3,3,3,0,0,
        0,4,4,0,0,3,0,0,0,0,
        0,4,4,0,0,2,0,0,0,0,
        0,7,7,0,0,2,2,2,0,0,
        0,0,7,7,1,1,1,1,4,4,
        0,0,0,0,0,0,0,0,4,4,
    }},
    {'M', {
        0,7,7,7,7,6,6,6,5,5,
        0,0,7,7,7,7,6,5,5,0,
        0,0,0,3,3,3,0,0,0,0,
        0,0,0,0,0,3,3,3,3,0,
        0,0,0,0,0,0,0,0,3,0,
        0,0,0,0,0,0,0,0,2,0,
        0,0,0,0,0,2,2,2,2,0,
        0,0,0,2,2,2,0,0,0,0,
        0,0,5,5,6,7,7,7,7,0,
        0,5,5,6,6,6,7,7,7,7,
    }},
    {'E', {
        5,5,0,0,0,0,0,0,7,7,
        1,5,5,1,1,1,1,7,7,1,
        1,3,3,2,2,3,3,2,2,1,
        1,3,0,0,2,3,0,0,2,1,
        1,3,0,0,2,3,0,0,2,1,
    }},
    {'O', {
        0,0,0,5,5,7,7,0,0,0,
        0,7,5,5,0,0,7,7,5,0,
        7,7,0,0,0,0,0,0,5,5,
        7,0,0,0,0,0,0,0,0,5,
        5,0,0,0,0,0,0,0,0,7,
        5,5,0,0,0,0,0,0,7,7,
        0,5,7,7,0,0,5,5,7,0,
        0,0,0,7,7,5,5,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
    }},

    {'V', {
        5,5,0,0,0,0,0,0,0,0,
        0,5,5,5,5,0,0,0,0,0,
        0,0,0,0,5,5,5,5,0,0,
        0,0,0,0,0,0,0,5,5,6,
        0,0,0,0,0,0,0,0,6,6,
        0,0,0,0,0,0,0,7,7,6,
        0,0,0,0,7,7,7,7,0,0,
        0,7,7,7,7,0,0,0,0,0,
        7,7,0,0,0,0,0,0,0,0,
    }},
    {' ', {
        0,0,0,0,0,0,0,0,0,0,
    }}
};




std::vector<int> generate_font_squares(const char * text) {
        std::vector<int> out;
        int offset = 0;
        int charidx = 0;
        int maxcol;
        while (text[charidx] != '\0') {

            for (int column = 0; column < font_bitmaps.at(text[charidx]).size() / 10; column++) {
                for (int row = 0; row < 10; row++) {
                    int type = font_bitmaps.at(text[charidx]).at(row + column * 10);
                    if (type) {
                        out.push_back(column + offset);
                        maxcol = column + offset;
                        out.push_back(row);
                        out.push_back(type);
                    }

                }
            }

            offset += font_bitmaps.at(text[charidx]).size() / 10;
            offset += 1;

            charidx++;
        }


        return out;
}




ma_engine soundengine;
lua_State* LS;

bool plays_sound;
bool plays_music;

void play_sound(const char *file) {
    if (plays_sound) ma_engine_play_sound(&soundengine, file, NULL);
}

ma_sound music;

void play_music(const char *file) {
    static bool is_init = false;
    if (is_init) ma_sound_uninit(&music);

    ma_sound_init_from_file(&soundengine,file,0,nullptr,nullptr,&music);
    is_init = true;

    if (plays_music) {
        ma_sound_start(&music);
    }
}



enum gamestates {NOT_STARTED, RUNNING, BLOCK_OUT, PAUSED};
enum pieces {I = 1,J,L,O,S,T,Z};
enum piece_generation {RANDOM, SEVENBAG,TGM, TGM2, TGM3}; //Implemented bis auf TGM3
enum lock_delay_systems {NO_DELAY, GRAVITY, ENTRY_RESET, MOVE_RESET, STEP_RESET}; //Implemented
enum rotation_systems {ARIKA, NINTENDO_RIGHT_HANDED, NINTENDO_LEFT_HANDED, ORIGINAL, SEGA, SUPER, TETRIS64}; //implemented, noch keine Daten

struct ivec2 {
    int x;
    int y;
};

struct vec3 {
    float x;
    float y;
    float z;
};

struct rotation_system {
    std::unordered_map<enum pieces, std::array<std::array<std::array<bool,5>, 5>, 4>> positions;
    std::unordered_map<enum pieces, std::array<std::vector<struct ivec2>,4>> wallkicks_left;
    std::unordered_map<enum pieces, std::array<std::vector<struct ivec2>,4>> wallkicks_right;
    std::unordered_map<enum pieces, struct ivec2> initial_position;
};

rotation_system empty_system{
    .positions = {
        {I, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {O, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {S, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {Z, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {J, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {L, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
        {T, std::array<std::array<std::array<bool,5>, 5>, 4>{{}}},
    },
    .wallkicks_left = std::unordered_map<enum pieces, std::array<std::vector<struct ivec2>,4>>{{
        {I,{{}}},
        {O,{{}}},
        {S,{{}}},
        {Z,{{}}},
        {J,{{}}},
        {L,{{}}},
        {T,{{}}},

    }},
    .wallkicks_right = std::unordered_map<enum pieces, std::array<std::vector<struct ivec2>,4>>{{
        {I,{{}},},
        {O,{{}},},
        {S,{{}},},
        {Z,{{}},},
        {J,{{}},},
        {L,{{}},},
        {T,{{}},},
    }},

    .initial_position = {{I, {0,0}}, {O, {0,0}},{S, {0,0}},{Z, {0,0}},{J, {0,0}},{L, {0,0}},{T, {0,0}}}, //Ovewritten by lua
};

struct piece {
    enum pieces type;
    int row;
    int column;
    int rotation;
    double lock_delay;
    double gravity;
    std::array<std::array<bool, 4>, 4> binmap;
};

struct shardData {
    int x;
    int y;
    int type;
    unsigned int random;
    float creation_time;
    shardData(int x, int y, int type, unsigned int random, float creation_time)
    : x(x), y(y), type(type), random(random), creation_time(creation_time) {}
};

class Game {
    private:
        bool line_clear_animations;
        bool render_shadow;
        bool highlight_col;
        enum piece_generation randomizer;
        enum lock_delay_systems lock_delay_system;
        rotation_system rotation_sys = empty_system;
        double lock_delay;

        double soft_drop_time;


        std::deque<enum pieces> next_pieces;
        bool can_pocket = true;
        std::queue<enum pieces> pieces_queue;
        std::array<std::array<int8_t, 10>, 22> field = {};
        std::queue<pieces> queue;
        struct piece active_piece;
        double lock_delay_timer;
        std::optional<enum pieces> pocket_piece = {};




        void load_rotation_system() {
            const std::array<const char *,4> directions = {"NORTH","WEST","SOUTH","EAST"};
            const std::array<const char *,7> piece_names = {"I","J","L","O","S","T","Z"};

            lua_getglobal(LS, "ROTATION_SYSTEM");
            if (!lua_istable(LS, -1)) printf("WASNT ABLE TO GET RT SYSTEM TABLE");

            //Iterate over Pieces
            for (int i = 0; i <piece_names.size(); i++) {
                lua_getfield(LS, -1, piece_names[i]);


                lua_getfield(LS, -1, "POSITION");
                for (int direction = 0; direction < 4; direction++) {
                    lua_getfield(LS, -1, directions[direction]);
                    for (int sq = 1; sq < 5; sq++) {
                        lua_geti(LS, -1,sq);

                        lua_geti(LS, -1,1);
                        int row = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);
                        lua_geti(LS, -1,2);
                        int col = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);

                        lua_pop(LS, 1);
                        rotation_sys.positions.at(static_cast<enum pieces>(i+1)).at(direction).at(row).at(col) = true;
                    }
                    lua_pop(LS, 1);
                }
                lua_pop(LS, 1);


                lua_getfield(LS, -1, "INITIAL_POSITION");
                lua_geti(LS, -1,1);
                int row = lua_tointeger(LS, -1);
                lua_pop(LS, 1);
                lua_geti(LS, -1,2);
                int col = lua_tointeger(LS, -1);
                lua_pop(LS, 1);
                rotation_sys.initial_position.at(static_cast<enum pieces>(i+1)).y = col;
                rotation_sys.initial_position.at(static_cast<enum pieces>(i+1)).x = row;
                lua_pop(LS, 1);


                lua_getfield(LS, -1, "WALLKICKS_L");
                for (int direction = 0; direction < 4; direction++) {
                    lua_getfield(LS, -1, directions[direction]);


                    for (int idx = 1; idx <= lua_rawlen(LS, -1); idx++) {
                        lua_geti(LS, -1,idx);

                        lua_geti(LS, -1,1);
                        int row = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);
                        lua_geti(LS, -1,2);
                        int col = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);
                        lua_pop(LS, 1);
                        rotation_sys.wallkicks_left.at(static_cast<enum pieces>(i+1)).at(direction).push_back({row, col});
                    }
                    lua_pop(LS, 1);
                }
                lua_pop(LS, 1);

                lua_getfield(LS, -1, "WALLKICKS_R");
                for (int direction = 0; direction < 4; direction++) {
                    lua_getfield(LS, -1, directions[direction]);


                    for (int idx = 1; idx <= lua_rawlen(LS, -1); idx++) {
                        lua_geti(LS, -1,idx);

                        lua_geti(LS, -1,1);
                        int row = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);
                        lua_geti(LS, -1,2);
                        int col = lua_tointeger(LS, -1);
                        lua_pop(LS, 1);
                        lua_pop(LS, 1);
                        rotation_sys.wallkicks_right.at(static_cast<enum pieces>(i+1)).at(direction).push_back({row, col});

                    }
                    lua_pop(LS, 1);
                }
                lua_pop(LS, 1);


                lua_pop(LS, 1);
            }
            lua_pop(LS, 1);
        }

        void mark_lines() {
            bool marked = false;
            int number_cleared = 0;
            for (int i = 0; i < 22; i++) {
                if (std::all_of(field.at(i).begin(), field.at(i).end(), []( const bool v){ return v; })) {
                    marked = true;
                    line_cleared_timer = line_clear_time;
                    for(int j = 0; j < 10; j++) {
                        field.at(i).at(j) += 50;
                        }
                    }
                }

                if (marked) play_sound("assets/sounds/freeze.mp3");

            }

        void clear_marked() {
            int number_cleared = 0;
            for (int i = 0; i < 22; i++) {
                if (field.at(i).at(0) > 50) {


                    shards.reserve(shards.size() + 40);
                    for (int x = 0; x < 10; x++) {
                        shards.emplace_back(x,i,field.at(i).at(x), (unsigned int) random(), (float) glfwGetTime());
                    }

                    lines_cleared++;
                    number_cleared++;
                    for (int k = i; k > 0; k--) {
                        for(int j = 0; j < 10; j++) {
                            field.at(k).at(j) = field.at(k-1).at(j);

                        }
                    }
                }
            }
            play_sound("assets/sounds/sfx/crack.mp3");
            score_points(number_cleared);
            if (score >= get_points_for_levelup()) level++;
        }



        void clear_lines() {
            int number_cleared = 0;
            for (int i = 0; i < 22; i++) {

                if (std::all_of(field.at(i).begin(), field.at(i).end(), []( const bool v){ return v; })) {
                    lines_cleared++;
                    number_cleared++;
                    for (int k = i; k > 0; k--) {
                        for(int j = 0; j < 10; j++) {
                            field.at(k).at(j) = field.at(k-1).at(j);
                        }
                    }
                }
            }

            score_points(number_cleared);

            if (score >= get_points_for_levelup()) level++;

        }


        void score_points(int rows_cleared) {
            static std::array<int, 4> points = []() {
                    std::array<int, 4> arr = {};

                    lua_getglobal(LS, "POINTS");

                    lua_getfield(LS, -1, "ONE_R");
                    arr.at(0) = lua_tointeger(LS, -1);
                    lua_pop(LS, 1);

                    lua_getfield(LS, -1, "TWO_R");
                    arr.at(1) = lua_tointeger(LS, -1);
                    lua_pop(LS, 1);

                    lua_getfield(LS, -1, "THREE_R");
                    arr.at(2) = lua_tointeger(LS, -1);
                    lua_pop(LS, 1);

                    lua_getfield(LS, -1, "FOUR_R");
                    arr.at(3) = lua_tointeger(LS, -1);
                    lua_pop(LS, 1);

                    lua_pop(LS, 1); //pop table

                    return arr;
            }();

            if (rows_cleared > 0 && rows_cleared <= 4)
            score += points[rows_cleared-1];


        }

        int field_hash() {
            int c = 0;
            for (int i = 0; i < field.size(); i++) {
                for (int j = 0; j <field.at(0).size(); j++) {
                    c += field[i][j];
                }
            }
            return c;
        }


        bool is_in_drop_preview(int row, int column) {
            if (column < active_piece.column || column >active_piece.column + 4) return false;
            static int lastRow = 0;
            static int lastCol = 0;
            static int hash = 0;
            static int last_counter = 0;
            static int last_rot = 0;

            int counter = 0;
            int current_hash = field_hash();
            if (lastRow == active_piece.row && lastCol == active_piece.column && hash == current_hash && last_rot == active_piece.rotation) {
                counter = last_counter;
            } else {

                while (true) {
                    active_piece.row++;
                    if (piece_collides() || piece_is_out_of_bounds()) {
                        active_piece.row--;
                        break;
                    }
                    counter++;
                }
                active_piece.row -= counter;

                lastRow = active_piece.row;
                lastCol = active_piece.column;
                hash = current_hash;
                last_counter = counter;
                last_rot = active_piece.rotation;
            }
            return piece_covers_position(row-counter, column);


        }

        bool is_in_column_highlight(int column) {
            for (int r = 0; r < 5; r++) {
                for (int c = 0; c < 5; c++) {
                    if (get_binmap_value(r, c)) {
                        int actual_col = active_piece.column + c;

                        if (actual_col == column) return true;
                    }
                }
            }
            return false;
        }

        void rotate_left() {
            active_piece.rotation = (active_piece.rotation +1) % 4;

        }

        void rotate_right() {
            active_piece.rotation = (active_piece.rotation +3) % 4;


        }


        bool get_binmap_value(int row, int column) {
            return rotation_sys.positions.at(active_piece.type).at(active_piece.rotation).at(row).at(column);
        }

        bool piece_is_out_of_bounds() {


            for (int row = 0; row < 5; row++) {
                for (int column = 0; column < 5; column++) {
                    int actual_row = row + active_piece.row;
                    int actual_col = column + active_piece.column;
                    if(get_binmap_value(row, column))
                    //if (active_piece.binmap.at(row).at(column))
                    {
                        if (actual_row >= 22 || actual_row < 0) return true;
                        if (actual_col < 0 || actual_col > 9) return true;
                    }
                }
            }
            return false;

        }

        bool piece_collides() {
            for (int row=0; row < 5; row++) {
                for (int column=0; column < 5; column++) {
                    int actual_row = row + active_piece.row;
                    int actual_column = column + active_piece.column;
                    if (actual_row >= 22) continue;
                    if (actual_column < 0 || actual_column > 9) continue;

                    if (get_binmap_value(row, column)) {
                        if (field.at(actual_row).at(actual_column)) return true;
                    };
                }
            }
            return false;
        }

        bool can_move_down() {
            active_piece.row++;
            if (piece_collides() || piece_is_out_of_bounds()) {
                active_piece.row--;
                return false;
            }
            active_piece.row--;
            return true;



        }

        void gravity() {
            if (can_move_down()) {
                active_piece.row++;
            }
        }



        bool piece_covers_position(int row, int column) {


            if (column < active_piece.column || column > active_piece.column+4) return false;
            else if (row < active_piece.row || row >active_piece.row + 4) return false;

            int kernel_row = row - active_piece.row;
            int kernel_column = column - active_piece.column;

            return get_binmap_value(kernel_row, kernel_column);


        }

        enum pieces random_piece() {
            return static_cast<pieces>(rand() % 7 + 1);
        }


        void test_block_out() {
            for (int row= 0; row < 5; row++) {
                for (int column=0; column < 5; column++) {
                    int actual_row = row + active_piece.row;
                    int actual_col = column + active_piece.column;
                    if (get_binmap_value(row, column) && field.at(actual_row).at(actual_col) > 0) {
                        printf("BLOCK OUT!\n");
                        gamestate = BLOCK_OUT;
                        block_out_time =glfwGetTime();
                        return;
                    }
                }
            }
        }
        void lock() {
            can_pocket = true;


            for (int row= 0; row < 5; row++) {
                for (int column=0; column < 5; column++) {
                    int actual_row = row + active_piece.row;
                    int actual_col = column + active_piece.column;
                    if (get_binmap_value(row, column)) {
                        field.at(actual_row).at(actual_col) = active_piece.type;

                    }
                }
            }

            if (line_clear_animations) mark_lines();
            else clear_lines();
        }


        int get_points_for_levelup() {
            static int last_level = -1;
            static int last_points = 0.0;

            if (level+1 == last_level) return last_points;
            lua_getglobal(LS, "POINTS_REQUIRED");
            lua_pushnumber(LS, level+1);
            lua_pcall(LS, 1, 1, 0);
            last_points = lua_tointeger(LS, -1);
            last_level = level+1;
            return last_points;
        }

        double get_gravity() {
            static int last_level = -1;
            static double last_gravity = 0.0;

            if (level == last_level) return last_gravity;


            lua_getglobal(LS, "GRAVITY");
            lua_pushnumber(LS, level);
            lua_pcall(LS, 1, 1, 0);

            last_gravity = lua_tonumber(LS, -1);
            last_level = level;
            return last_gravity;


            //return 2. / (1. + std::powf(2., level / 4.));
        }

        void next_piece() {
            generate_piece();
            struct piece p;
            p.type = next_pieces.front();
            p.row = rotation_sys.initial_position.at(p.type).y;
            p.column = rotation_sys.initial_position.at(p.type).x;
            p.gravity = get_gravity();
            p.lock_delay = 1.0;
            p.rotation = 0;
            active_piece = p;
            next_pieces.pop_front();
            test_block_out();
        }

        void generate_piece() {
            static std::random_device rd;
            static std::mt19937 g(rd());
            std::array<enum pieces, 35> tgm3bag= {I,I,I,I,I,S,S,S,S,S,Z,Z,Z,Z,Z,T,T,T,T,T,J,J,J,J,J,L,L,L,L,L,O,O,O,O,O};

            static std::array<enum pieces,7> sevenbag = []{
                std::array<pieces, 7> bag = {I,S,Z,T,J,L,O};
                std::shuffle(bag.begin(), bag.end(),g);
                return bag;

            }();
            static int sevenbag_idx = 0;


            static std::array<enum pieces,4> tgm_history = {Z,(randomizer == TGM) ? Z : S,(randomizer == TGM) ? Z : S,Z};
            int tgm_idx = 0;

            enum pieces type;

            switch(randomizer) {
                case RANDOM:
                    type = random_piece();
                    break;
                case SEVENBAG:
                    type = sevenbag.at(sevenbag_idx);
                    if (sevenbag_idx == 6) std::shuffle(sevenbag.begin(), sevenbag.end(),g);
                    sevenbag_idx = (sevenbag_idx +1) % 7;

                    break;

                case TGM:
                    type = random_piece();
                    for (int i = 0; i < 3; i++) {
                        if (std::count(tgm_history.begin(), tgm_history.end(), type) > 0) {
                            type = random_piece();
                        } else break;
                    }
                    tgm_history.at(tgm_idx) = type;
                    tgm_idx = (tgm_idx +1) % 4;

                    break;
                case TGM2:
                    type = random_piece();
                    for (int i = 0; i < 5; i++) {
                        if (std::count(tgm_history.begin(), tgm_history.end(), type) > 0) {
                            type = random_piece();
                        } else break;
                    }
                    break;
                    tgm_history.at(tgm_idx) = type;
                    tgm_idx = (tgm_idx +1) % 4;

                case TGM3:
                    break;

            }
           next_pieces.push_back(type);
        }


    public:
        double block_out_time;
        enum gamestates gamestate = NOT_STARTED;

        bool has_pocket;
        bool show_queue;
        std::vector<shardData> shards = {};


        double line_cleared_timer = 0.0;

        double line_clear_time = 0.5;
        int lines_cleared = 0;
        int level = 0;
        int score = 0;

        void pocket() {
            if (!has_pocket) return;

            if (can_pocket && !pocket_piece.has_value()) {
                pocket_piece = active_piece.type;
                next_piece();
                can_pocket = false;
            } else if (can_pocket) {
                enum pieces tmp = pocket_piece.value();
                    pocket_piece = active_piece.type;
                    struct piece p;
                    p.type = tmp;
                    p.row = rotation_sys.initial_position.at(p.type).y;
                    p.column = rotation_sys.initial_position.at(p.type).x;
                    p.gravity = get_gravity();
                    p.lock_delay = 1.0;
                    p.rotation = 0;
                    active_piece = p;
                    can_pocket = false;



            }
        }

        void soft_drop() {
            gravity();
        }

        void sonic_drop() {
            while (can_move_down()) {
                gravity();
            }
        }

        void hard_drop() {
            play_sound("assets/sounds/drop.mp3");
            while (can_move_down()) {
                gravity();
            }
            lock();
            next_piece();

        }


        void rotate_r() {
            rotate_right();

            for (auto v:rotation_sys.wallkicks_right.at(active_piece.type).at(active_piece.rotation)) {
                active_piece.row -= v.y;
                active_piece.column += v.x;
                if (! (piece_is_out_of_bounds() || piece_collides())) {
                    if (lock_delay_system == MOVE_RESET) lock_delay_timer = lock_delay;

                    return;
                }
                active_piece.row += v.y;
                active_piece.column -= v.x;
            }
            rotate_left();
        }

        void rotate_l() {
            rotate_left();

            for (auto v:rotation_sys.wallkicks_left.at(active_piece.type).at(active_piece.rotation)) {
                active_piece.row -= v.y;
                active_piece.column += v.x;
                if (! (piece_is_out_of_bounds() || piece_collides())) {
                    if (lock_delay_system == MOVE_RESET) lock_delay_timer = lock_delay;

                    return;
                }
                active_piece.row += v.y;
                active_piece.column -= v.x;
            }
            rotate_right();
        }
        void move_left() {
            active_piece.column--;
            if (piece_is_out_of_bounds() || piece_collides()) {active_piece.column++; return;}
            if (lock_delay_system == MOVE_RESET) {

                lock_delay_timer = lock_delay;
            }

        }

        void move_right() {
            active_piece.column++;
            if (piece_is_out_of_bounds() || piece_collides()) {active_piece.column--; return;}
            if (lock_delay_system == MOVE_RESET) lock_delay_timer = lock_delay;
        }
        std::array<int8_t, 232> squares() {

            //std::vector<int> out = {};
            std::array<int8_t, 232> out = {};


            memcpy(out.data(), &field.at(2) , 200);
            int idx = 0;

            if (gamestate == NOT_STARTED) return out;


            for (int row = 2; row < 22; row++) {
                for (int column = 0; column < 10; column++) {
                    if (field[row][column] != 0) {
                        //out[idx] = (field[row][column]);
                    } else if (piece_covers_position(row, column) && gamestate != BLOCK_OUT) {
                        out[idx] = (active_piece.type);
                    } else if (render_shadow && is_in_drop_preview(row, column)  && gamestate != BLOCK_OUT) {
                        out[idx] = (8);
                    } else if (highlight_col && is_in_column_highlight(column)  && gamestate != BLOCK_OUT) {
                        out[idx] = (active_piece.type + 100);
                    }
                    idx++;
                }
            }

            if (has_pocket && pocket_piece.has_value()) {
                    std::array<std::array<bool, 5>, 5> pocket_bitmap = rotation_sys.positions.at(pocket_piece.value()).at(0);
                    for (int r = 0; r < 4; r++) {
                        for (int c = 0; c < 4; c++) {
                            if (pocket_piece.has_value() && pocket_bitmap.at(r).at(c)) out[idx] = (pocket_piece.value());
                            idx++ ;
                        }
                    }
            } else idx += 16;

            if (show_queue) {
                std::array<std::array<bool, 5>, 5> next_piece_bitmap = rotation_sys.positions.at(next_pieces.at(0)).at(0);
                for (int r = 0; r < 4; r++) {
                    for (int c = 0; c < 4; c++) {
                        if (next_piece_bitmap.at(r).at(c)) out[idx] = (next_pieces.at(0));
                        idx++;

                    }
                }
            }


        return out;


        }

        bool soft_drops = false;
        Game() {




            load_rotation_system();

            lua_getglobal(LS, "CLEAR_ANIMATIONS");
            line_clear_animations = lua_toboolean(LS, -1);
            lua_pop(LS, 1);


            lua_getglobal(LS, "POCKET");
            has_pocket = lua_toboolean(LS, -1);
            lua_pop(LS, 1);

            lua_getglobal(LS, "QUEUE");
            show_queue = lua_toboolean(LS, -1);
            lua_pop(LS, 1);

            lua_getglobal(LS, "SHOW_SHADOW");
            render_shadow = lua_toboolean(LS, -1);
            lua_pop(LS, 1);

            lua_getglobal(LS, "HIGHLIGHT_COL");
            highlight_col = lua_toboolean(LS, -1);
            lua_pop(LS, 1);


            lua_getglobal(LS, "LOCK_DELAY_TIME");
            lock_delay = lua_tonumber(LS, -1);
            lua_pop(LS, 1);
            lock_delay_timer = lock_delay;

            lua_getglobal(LS, "SOFT_DROP_SPEED");
            soft_drop_time = lua_tonumber(LS, -1);
            lua_pop(LS, 1);

            lua_getglobal(LS, "PIECE_GENERATION");
            randomizer = static_cast<enum piece_generation>(lua_tointeger(LS, -1));
            lua_pop(LS, 1);

            lua_getglobal(LS, "LOCK_DELAY_SYSTEM");
            lock_delay_system = static_cast<enum lock_delay_systems>(lua_tointeger(LS, -1));
            lua_pop(LS, 1);


            rotation_system rotation_sys = empty_system;


            generate_piece();
            generate_piece();
            generate_piece();
            next_piece();

        }

        void run(double time) {
            if (gamestate != RUNNING) return;

            static double last_drop = 0.0;
            static double last_time = 0.0;
            double deltatime = time - last_time;
            last_time = time;


            static double shard_lifetime = 0.0;
            if (shard_lifetime > 0.0) {
                shard_lifetime -= deltatime;
                if (shard_lifetime <= 0.) shards.clear();
            }

            if (line_clear_animations && line_cleared_timer > 0.0) {
                line_cleared_timer -= deltatime;
                if (line_cleared_timer <= 0.0) {
                    clear_marked();
                    shard_lifetime = 3.0;
                    last_drop = time;
                }
                return;
            }


            if (!can_move_down()) lock_delay_timer -= deltatime;

            if (time - last_drop > (soft_drops ? soft_drop_time : active_piece.gravity)) {
                if (can_move_down()) {
                    gravity();
                    if (lock_delay_system == MOVE_RESET || lock_delay_system == STEP_RESET) lock_delay_timer = lock_delay;
                    if(!can_move_down() && lock_delay_system == NO_DELAY) {
                         lock();
                         next_piece();
                    }


                } else {
                    if (lock_delay_timer <= 0.0 || lock_delay_system == GRAVITY) {
                        lock();
                        next_piece();
                        lock_delay_timer = lock_delay;
                    }


                }
                last_time = time;
                last_drop = time;
            }
        }
};

class Window {
private:
    int vertices[20] = {
        0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9
    };

    GLFWwindow *window;
    Game game;

    static void error_callback(int error, const char* description)
    {
        fprintf(stderr, "Error: %s\n", description);
    }

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    std::vector<int> textdata = {};
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }


    float get_aspect_ratio() {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        float aspectRatio = (float)width / (float)height;
        return aspectRatio;
    }
public:


    Window() {
        lua_getglobal(LS, "SCREEN_WIDTH"); // get foo on the stack
        int screen_width = (int) lua_tonumber(LS, -1);
        lua_pop(LS, 1);
        lua_getglobal(LS, "SCREEN_HEIGHT"); // get foo on the stack
        int screen_height = (int) lua_tonumber(LS, -1);
        lua_pop(LS, 1);

        lua_getglobal(LS, "FULLSCREEN"); // get foo on the stack
        bool fullscreen = (int) lua_toboolean(LS, -1);
        lua_pop(LS, 1);




        printf("Started window\n");
        glfwSetErrorCallback(error_callback);
        if (!glfwInit()) {throw "Couldnt init glfw";}
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHintString(GLFW_WAYLAND_APP_ID,"io.github.tuxtris.Tuxtris");
        if (screen_width == 0 || screen_height == 0) {


            GLFWmonitor *monitor = glfwGetPrimaryMonitor();
            int x, y;
            glfwGetMonitorWorkarea(monitor, &x, &y, &screen_width, &screen_height);
        }



        window = glfwCreateWindow(screen_width, screen_height, "Tuxtris", fullscreen ? glfwGetPrimaryMonitor() :nullptr, nullptr);
        if (!window) {throw "Couldnt create window";}
        int iconwidth, iconheight, nrChannels;
        unsigned char *data = stbi_load("assets/icon256.bmp", &iconwidth, &iconheight, &nrChannels, STBI_rgb_alpha);
        printf("DATA %d %d\n", iconwidth, iconheight);
        GLFWimage icon;
        icon.width = iconwidth;
        icon.height = iconheight;
        icon.pixels = data;
        glfwSetWindowIcon(window, 1, &icon);
        stbi_image_free(data);



        glfwSetKeyCallback(window, key_callback);
        glfwMakeContextCurrent(window);
        glfwSwapInterval(1); //VSYNC
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);




        printf("OpenGL: %s\n", glGetString(GL_VERSION));
        printf("Renderer: %s\n", glGetString(GL_RENDERER));
        printf("GLSL: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

    }

    ~Window() {
        glfwDestroyWindow(window);
        glfwTerminate();
    }





    bool simpleBG = true;
    void new_image(int level) {
        static std::vector<const char *> filenames = [] {
            static std::vector<const char *> v;

            lua_getglobal(LS, "BG_IMAGE_FILES");

            int number_elements = lua_rawlen(LS, -1);
            v.reserve(number_elements);

            for (int i = 1; i <= number_elements; i++) {
                lua_geti(LS, -1, i);

                v.push_back(lua_tostring(LS, -1));
                lua_pop(LS, 1);
            }
            lua_pop(LS, 1);
            return v;


        } ();
        std::string filename = std::string(filenames.at(level % filenames.size()));

        if (filename.substr(filename.length()-4, filename.length()) == std::basic_string("glsl")) {
            simpleBG = false;
            bgfancystarttime = glfwGetTime();
            if (bgfancyProgram != 0) {
                glDeleteProgram(bgfancyProgram);
            }
            bgfancyProgram = compose_program("shaders/background/vertex.glsl",filename.data()).value();
            glVertexAttribIPointer(0, 2, GL_INT, 2 * sizeof(int), (void*) 0);
            glEnableVertexAttribArray(0);
        } else {
            simpleBG = true;

            glBindVertexArray(bgVAO);
            glBindBuffer(GL_ARRAY_BUFFER, bgVBO);
            int width, height, nrChannels;
            unsigned char *data = stbi_load(filenames.at(level % filenames.size()), &width, &height, &nrChannels, STBI_rgb);
            unsigned int bgtexture;
            glGenTextures(1, &bgtexture);
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, bgtexture);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        }


    }

    bool anyKeyPressed()
    {
        for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; key++)
        {
            if (glfwGetKey(window, key) == GLFW_PRESS)
                return true;
        }
        if (GLFW_TRUE == glfwJoystickPresent(GLFW_JOYSTICK_1)) {
            int count;
            const unsigned char* buttons = glfwGetJoystickButtons(GLFW_JOYSTICK_1, &count);
            for (int i = 0; i < 20; i++) {
                if (buttons[i] == GLFW_PRESS) return true;
            }
        }
        return false;
    }


    double game_started_time = 0.0;
    double block_out_time = 0.0;
    void handle_input() {
        static double next_right;
        static double next_left;

        static bool right_pressed = false;
        static bool left_pressed = false;
        static bool up_pressed = false;
        static bool down_pressed = false;
        static bool space_pressed = false;
        static bool shift_pressed = false;
        static bool p_pressed = false;
        static bool ctrl_pressed = false;

        static bool RL_pressed = false; //Controller only, rotate Rotate Counter Clockwise

        static double restart_time = 0.0;

        GLFWgamepadstate state;

        int present = GLFW_TRUE == glfwJoystickPresent(GLFW_JOYSTICK_1);
        int count;

        //if (present) printf("Joystick present!\n");
        const unsigned char empty[20] = {};
        const unsigned char* buttons = present ? glfwGetJoystickButtons(GLFW_JOYSTICK_1, &count): empty;

        // 0 -> A
        // 1 -> B
        // 2 -> X
        // 3 -> Y
        // 4 -> LB
        // 5 -> RB
        // 6 -> -
        // 7 -> +
        // 8 -> Heart / Super
        // 9 -> LEFT STICK PUSH
        // 10 -> RIGHT STICK PUSH
        // 11 -> UP
        // 12 -> RIGHT
        // 13 -> DOWN
        // 14 -> LEFT

        if (game.gamestate == NOT_STARTED && anyKeyPressed() && glfwGetTime() - restart_time > 1.0) {game.gamestate = RUNNING; game_started_time = glfwGetTime();}

        if (game.gamestate == BLOCK_OUT && anyKeyPressed() && glfwGetTime() - game.block_out_time > 1.0) {
            restart_time = glfwGetTime();
            game = Game();

        }



        if ((glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS || buttons[7] == GLFW_PRESS) && !p_pressed) {
            if (game.gamestate == RUNNING) {
                game.gamestate = PAUSED;
            } else if (game.gamestate == PAUSED) {
                game.gamestate = RUNNING;
            }
        }
        p_pressed = glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS || buttons[7] == GLFW_PRESS;



        if (game.gamestate == RUNNING) {



            if ((glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || buttons[4] == GLFW_PRESS || buttons[5] == GLFW_PRESS) && !shift_pressed) game.pocket();
            shift_pressed = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || buttons[4] == GLFW_PRESS || buttons[5] == GLFW_PRESS;


            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || buttons[12] == GLFW_PRESS) {
                if (!right_pressed) {
                    game.move_right();
                    next_right = glfwGetTime() + 0.2;
                }
                if (next_right < glfwGetTime()) {
                    game.move_right();
                    next_right = glfwGetTime() + 0.05;
                }

            }

            right_pressed = glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || buttons[12] == GLFW_PRESS;
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS  || buttons[14] == GLFW_PRESS) {
                if (!left_pressed) {
                    game.move_left();
                    next_left = glfwGetTime() + 0.2;
                }
                if (next_left < glfwGetTime()) {
                    game.move_left();
                    next_left = glfwGetTime() + 0.05;
                }

            }
            left_pressed = glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS  || buttons[14] == GLFW_PRESS;



            if ((glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS || buttons[3] == GLFW_PRESS || buttons[0] == GLFW_PRESS) && !up_pressed) game.rotate_r();
            up_pressed = glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS || buttons[3] == GLFW_PRESS || buttons[0] == GLFW_PRESS;

            if ((buttons[1] == GLFW_PRESS || buttons[2] == GLFW_PRESS) && !RL_pressed) game.rotate_l();
            RL_pressed = buttons[1] == GLFW_PRESS || buttons[2] == GLFW_PRESS;


            game.soft_drops = glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || buttons[13] == GLFW_PRESS;

            down_pressed = glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || buttons[13] == GLFW_PRESS;

            if ((glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || buttons[6] == GLFW_PRESS) && !ctrl_pressed) game.sonic_drop();
            ctrl_pressed = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || buttons[6] == GLFW_PRESS;

            if((glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS  || buttons[11] == GLFW_PRESS) && !space_pressed) game.hard_drop();
            space_pressed = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS  || buttons[11] == GLFW_PRESS;
        }

    }

    std::vector<int> generate_text(const char *text, int startcol, int row) {
        std::vector<int> out = {};
        int indx = 0;
        while (text[indx] != '\0') {
            out.push_back(startcol + indx);
            out.push_back(row);
            out.push_back(text[indx]);
            indx++;
        }
        return out;
    };


    unsigned int VAO;
    unsigned int VBO; //Vertex Buffer Object

    unsigned int bgVAO;
    unsigned int bgVBO; //Vertex Buffer Object

    unsigned int bgfancyVAO;
    unsigned int bgfancyVBO; //Vertex Buffer Object


    unsigned int charVAO;
    unsigned int charVBO; //Vertex Buffer Object


    unsigned int shardVAO;
    unsigned int shardVBO; //Vertex Buffer Object

    unsigned int fontVAO;
    unsigned int fontVBO; //Vertex Buffer Object


    unsigned int textVAO;
    unsigned int textVBO;

    unsigned int bgfancyProgram = 0;
    double bgfancystarttime = 0;

    void loop() {






        glGenVertexArrays(1, &shardVAO);
        glBindVertexArray(shardVAO);
        glGenBuffers(1, &shardVBO);
        glBindBuffer(GL_ARRAY_BUFFER, shardVBO);
        //glBufferData(GL_ARRAY_BUFFER, sizeof(shardData) * shards.size(), shards.data(), GL_DYNAMIC_DRAW); //DYNAMIC DRAW later

        unsigned int shardProgram = compose_program("shaders/shards/vertex.glsl", "shaders/shards/geometry.glsl","shaders/shards/fragment.glsl", true).value();
        glUseProgram(shardProgram);
        GLsizei shard_vertex_size = 4 * sizeof(int) + sizeof(float);
        glVertexAttribIPointer(0, 2, GL_INT, shard_vertex_size, (void*) 0);
        glVertexAttribIPointer(1, 1, GL_INT, shard_vertex_size, (void*) (2 * sizeof(int)));
        glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, shard_vertex_size, (void*) (3 * sizeof(int)));
        glVertexAttribPointer(3, 1, GL_FLOAT,GL_FALSE,shard_vertex_size, (void*) (4 * sizeof(int)));

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(2);
        glEnableVertexAttribArray(3);
        glVertexAttribDivisor(0, 1);
        glVertexAttribDivisor(1, 1);
        glVertexAttribDivisor(2, 1);
        glVertexAttribDivisor(3, 1);

        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW); //DYNAMIC DRAW later
        unsigned int shaderProgram = compose_program("shaders/blocks/vertex.glsl", "shaders/blocks/geometry.glsl","shaders/blocks/fragment.glsl", true).value();
        glUseProgram(shaderProgram);
        glVertexAttribIPointer(0, 1, GL_BYTE, 1 * sizeof(int8_t), (void*) 0);
        glEnableVertexAttribArray(0);


        glGenVertexArrays(1, &bgVAO);
        glBindVertexArray(bgVAO);
        int bgvertices[8] {-1,1,1,1,-1,-1,1,-1};
        glGenBuffers(1, &bgVBO);
        glBindBuffer(GL_ARRAY_BUFFER, bgVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(bgvertices), bgvertices, GL_DYNAMIC_DRAW);
        unsigned int bgProgram = compose_program("shaders/background/vertex.glsl","shaders/background/fragment.glsl").value();
        glVertexAttribIPointer(0, 2, GL_INT, 2 * sizeof(int), (void*) 0);
        glEnableVertexAttribArray(0);

        glGenVertexArrays(1, &bgfancyVAO);
        glBindVertexArray(bgfancyVAO);
        glGenBuffers(1, &bgfancyVBO);
        glBindBuffer(GL_ARRAY_BUFFER, bgfancyVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(bgvertices), bgvertices, GL_DYNAMIC_DRAW);

        new_image(0);


        glGenVertexArrays(1, &textVAO);
        glBindVertexArray(textVAO);
        glGenBuffers(1, &textVBO);
        glBindBuffer(GL_ARRAY_BUFFER,textVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof("WHY AINT THIS WORKING"), "WHY AINT THIS WORKING", GL_DYNAMIC_DRAW);
        unsigned int textProgram = compose_program("shaders/text/vertex.glsl", "shaders/text/geometry.glsl", "shaders/text/fragment.glsl").value();
        glVertexAttribIPointer(0, 1, GL_BYTE, sizeof(char), (void*) 0);
        glEnableVertexAttribArray(0);


        int width, height, nrChannels;
        unsigned char *data = stbi_load("assets/basic_font.png", &width, &height, &nrChannels, STBI_grey);


        unsigned int texttexture;
        glGenTextures(1, &texttexture);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, texttexture);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
        glUniform1i(glGetUniformLocation(textProgram, "textTexture"),2);


        glGenVertexArrays(1, &charVAO);
        glBindVertexArray(charVAO);
        glGenBuffers(1, &charVBO);
        glBindBuffer(GL_ARRAY_BUFFER, charVBO);
        unsigned int charProgram = compose_program("shaders/characters/vertex.glsl","shaders/characters/geometry.glsl","shaders/characters/fragment.glsl").value();
        glVertexAttribIPointer(0, 2, GL_INT, 3 * sizeof(int), (void*) 0);
        glVertexAttribIPointer(1, 1, GL_INT, 3 * sizeof(int), (void*) (2 * sizeof(int)));//Position Attribute
        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);


        struct mcol charimage_data = load_image("assets/processed/font.bin").value();
        unsigned int chartexture;
        glGenTextures(1, &chartexture);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, chartexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, charimage_data.width, charimage_data.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, charimage_data.data);
        glGenerateMipmap(GL_TEXTURE_2D);
        delete[] charimage_data.data;


        std::vector<int> gameOverSQ = generate_font_squares("GAME OVER"); //68
        std::vector<int> fsq = generate_font_squares("TUXTRIS");

        glGenVertexArrays(1, &fontVAO);
        glBindVertexArray(fontVAO);
        glGenBuffers(1, &fontVBO);
        glBindBuffer(GL_ARRAY_BUFFER, fontVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(fsq.data()), fsq.data(), GL_DYNAMIC_DRAW); //DYNAMIC DRAW later
        unsigned int fontProgram = compose_program("shaders/font/vertex.glsl", "shaders/font/geometry.glsl","shaders/font/fragment.glsl", true).value();
        glUseProgram(fontProgram);
        glVertexAttribIPointer(0, 2, GL_INT, 3 * sizeof(int), (void*) 0);
        glVertexAttribIPointer(1, 1, GL_INT, 3 * sizeof(int), (void*) (2 * sizeof(int)));//Position Attribute
        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);


        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



        //std::vector<int> sq;
        std::array<int8_t, 232> sq;

        std::vector<int> txt;



        txt = generate_text("SCORE", 0, -12);
        textdata.insert(textdata.end(),txt.begin(), txt.end());

        txt = generate_text("LEVEL", 0, -15);
        textdata.insert(textdata.end(),txt.begin(), txt.end());

        txt = generate_text("LINES", 0, -18);
        textdata.insert(textdata.end(),txt.begin(), txt.end());


        int level = game.level;

        unsigned long framecount = 0;


        lua_getglobal(LS, "MUSIC_FILES");

        std::vector<const char *> songs = {};
        int n_songs = lua_rawlen(LS, -1);
        songs.reserve(n_songs);

        for (int i = 1; i <= n_songs; i++) {
            lua_geti(LS,-1 ,i);
            songs.push_back(lua_tostring(LS, -1));
            lua_pop(LS, 1);
        }
        lua_pop(LS, 1);

        play_music(songs.at(0));
        int music_ptr = 0;



        lua_getglobal(LS, "COLORS");


        std::array<const char*, 7> uniform_col_names = {"colorI", "colorJ", "colorL", "colorO", "colorS", "colorZ", "colorT"};

        for (auto s: uniform_col_names) {
            lua_getfield(LS, -1, s);
            lua_geti(LS, -1, 1);
            lua_geti(LS, -2, 2);
            lua_geti(LS, -3, 3);
            glUseProgram(fontProgram);
            glUniform3f(glGetUniformLocation(fontProgram, s), (float) lua_tonumber(LS, -3), (float) lua_tonumber(LS, -2), (float) lua_tonumber(LS, -1));
            glUseProgram(shaderProgram);
            glUniform3f(glGetUniformLocation(shaderProgram, s), (float) lua_tonumber(LS, -3), (float) lua_tonumber(LS, -2), (float) lua_tonumber(LS, -1));
            glUseProgram(shardProgram);
            glUniform3f(glGetUniformLocation(shardProgram, s), (float) lua_tonumber(LS, -3), (float) lua_tonumber(LS, -2), (float) lua_tonumber(LS, -1));
            lua_pop(LS, 4);


        }



        lua_pop(LS, 1);


        glfwSwapBuffers(window);
        Timer t("Loop, main",0);
        while (!glfwWindowShouldClose(window)) {


            if (ma_sound_at_end(&music)) {
                music_ptr = (music_ptr + 1) % songs.size();
                play_music(songs.at(music_ptr));
            }
            t.time("Reset Audio");

            handle_input();
            t.time("Handle Input");

            game.run(glfwGetTime());
            t.time("Run Game");

            if (level != game.level) {
                new_image(game.level);
                level = game.level;
            }
            t.time("New image Loaded");





            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);


            if (simpleBG) {
                glUseProgram(bgProgram);
                glUniform1i(glGetUniformLocation(bgProgram, "ourTexture"),1);
                glBindVertexArray(bgVAO);
                glBindBuffer(GL_ARRAY_BUFFER, bgVBO);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            } else {
                glUseProgram(bgfancyProgram);
                glUniform1f(glGetUniformLocation(bgfancyProgram, "time"),(float) (glfwGetTime() - bgfancystarttime));

                glBindVertexArray(bgfancyVAO);
                glBindBuffer(GL_ARRAY_BUFFER, bgfancyVBO);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            }
            t.time("Draw Backgr");


            sq = game.squares();
            glUseProgram(shaderProgram);
            glBindVertexArray(VAO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, sq.size() * sizeof(int), sq.data(), GL_DYNAMIC_DRAW);

            int freezeprogressLocation = glGetUniformLocation(shaderProgram, "freeze_animation_progress");
            glUniform1f(freezeprogressLocation, (game.line_clear_time-game.line_cleared_timer)/game.line_clear_time);
            glUniform1f(glGetUniformLocation(shaderProgram, "aspect_ratio"), get_aspect_ratio());


            //glDrawArrays(GL_POINTS, 0, 232);



            glUniform2i(glGetUniformLocation(shaderProgram, "startpos"), 0,0);
            glUniform1i(glGetUniformLocation(shaderProgram, "rowsize"), 10);
            glUniform1i(glGetUniformLocation(shaderProgram, "startid"), 0);


            glDrawArrays(GL_POINTS, 0, 200);
            glUniform2i(glGetUniformLocation(shaderProgram, "startpos"), -5,1);
            glUniform1i(glGetUniformLocation(shaderProgram, "rowsize"), 4);
            glUniform1i(glGetUniformLocation(shaderProgram, "startid"), 200);

            glDrawArrays(GL_POINTS, 200, 16);

            glUniform2i(glGetUniformLocation(shaderProgram, "startpos"), +11,1);
            glUniform1i(glGetUniformLocation(shaderProgram, "rowsize"), 4);
            glUniform1i(glGetUniformLocation(shaderProgram, "startid"), 216);
            glDrawArrays(GL_POINTS, 216, 16);

            t.time("Draw Squares");

            glUseProgram(textProgram);
            glBindVertexArray(textVAO);
            glBindBuffer(GL_ARRAY_BUFFER, textVBO);


            glActiveTexture(GL_TEXTURE2);
            glBindTexture(GL_TEXTURE_2D, texttexture);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

            glUniform1f(glGetUniformLocation(textProgram, "aspect_ratio"), get_aspect_ratio());
            glUniform2f(glGetUniformLocation(textProgram, "startpos"), -1.0,0.0);
            glUniform1f(glGetUniformLocation(textProgram, "size"), 0.1);
            glUniform1i(glGetUniformLocation(textProgram, "textTexture"),2);

            glDrawArrays(GL_POINTS, 0, 6); //draw first 6 chars


            t.time("Draw Text");



            if (game.gamestate == NOT_STARTED || game_started_time - glfwGetTime() > -2.0) {
                glUseProgram(fontProgram);
                glBindVertexArray(fontVAO);
                glBindBuffer(GL_ARRAY_BUFFER, fontVBO);
                glBufferData(GL_ARRAY_BUFFER, fsq.size() * sizeof(int), fsq.data(), GL_DYNAMIC_DRAW);

                float aspect_ratio = get_aspect_ratio();
                float size = game.gamestate == NOT_STARTED ? 0.05 :  0.05/0.02 * (game_started_time - glfwGetTime() + 2.0) / 100.0;
                float sizey = size; // 20 squares cover screen
                float sizex = sizey / aspect_ratio;
                int number_of_cols = 53;
                float total_size = sizex * number_of_cols;


                float total_height = size * 10;
                glUniform2f(glGetUniformLocation(fontProgram, "start_pos"),-total_size/2.0,total_height/2.0);
                glUniform1f(glGetUniformLocation(fontProgram, "size"),size);
                glUniform1f(glGetUniformLocation(fontProgram, "aspect_ratio"),get_aspect_ratio());

                glUniform1i(glGetUniformLocation(fontProgram, "render_flat"),false);
                glUniform1i(glGetUniformLocation(fontProgram, "render_black"),false);
                glDrawArrays(GL_POINTS, 0, fsq.size()/3);

            } else if (game.gamestate == BLOCK_OUT) {
                glUseProgram(fontProgram);
                glBindVertexArray(fontVAO);
                glBindBuffer(GL_ARRAY_BUFFER, fontVBO);
                glBufferData(GL_ARRAY_BUFFER, gameOverSQ.size() * sizeof(int), gameOverSQ.data(), GL_DYNAMIC_DRAW);

                float aspect_ratio = get_aspect_ratio();


                float size = glfwGetTime() - game.block_out_time > 1 ? 0.03 :(glfwGetTime() - game.block_out_time) * 0.03;
                float sizey = size; // 20 squares cover screen
                float sizex = sizey / aspect_ratio;
                int number_of_cols = 68;
                float total_size = sizex * number_of_cols;

                float total_height = size * 10;
                glUniform2f(glGetUniformLocation(fontProgram, "start_pos"),-total_size/2.0,total_height/2.0);
                glUniform1f(glGetUniformLocation(fontProgram, "size"),size);
                glUniform1i(glGetUniformLocation(fontProgram, "render_flat"),false);
                glUniform1i(glGetUniformLocation(fontProgram, "render_black"),false);
                glDrawArrays(GL_POINTS, 0, gameOverSQ.size()/3);

            }

            t.time("Draw Font");


            if (game.shards.size() > 0) {
                glUseProgram(shardProgram);
                glBindVertexArray(shardVAO);
                glBindBuffer(GL_ARRAY_BUFFER, shardVBO);
                glBufferData(GL_ARRAY_BUFFER, sizeof(shardData) * game.shards.size(), game.shards.data(), GL_DYNAMIC_DRAW); //this should only be done if shards is actually updated!

                int timelocation = glGetUniformLocation(shardProgram, "current_time");
                glUniform1f(timelocation, (float) glfwGetTime());
                glUniform1f(glGetUniformLocation(shardProgram, "aspect_ratio"), get_aspect_ratio());

                glDisable(GL_CULL_FACE);
                glDrawArraysInstanced(GL_POINTS, 0, 8,game.shards.size());
            }

            t.time("Draw Shards");


            if (game.gamestate != NOT_STARTED) {

                glUseProgram(charProgram);
                glUniform1f(glGetUniformLocation(charProgram, "aspect_ratio"), get_aspect_ratio());
                glUniform1i(glGetUniformLocation(charProgram, "ourTexture"),2);

                glBindVertexArray(charVAO);
                glBindBuffer(GL_ARRAY_BUFFER,charVBO);
                glBufferData(GL_ARRAY_BUFFER, textdata.size() * sizeof(int), textdata.data(), GL_DYNAMIC_DRAW);
                glDrawArrays(GL_POINTS, 0, textdata.size()/ 3);

                std::string score = std::to_string(game.score);
                std::string level = std::to_string(game.level);
                std::string lines = std::to_string(game.lines_cleared);

                txt  =  generate_text(score.data(), 6, -12);
                std::vector<int> tmp = generate_text(level.data(), 6, -15);
                txt.insert(txt.begin(),tmp.begin(),tmp.end());
                tmp = generate_text(lines.data(), 6, -18);
                txt.insert(txt.begin(),tmp.begin(),tmp.end());

                glBufferData(GL_ARRAY_BUFFER, txt.size() * sizeof(int), txt.data(), GL_DYNAMIC_DRAW);
                glDrawArrays(GL_POINTS, 0, txt.size()/ 3);
            }
            t.time("Draw Chars");

            GLenum err = glGetError();
            if (err != GL_NO_ERROR) std::cout << "OpenGL Error: " << err << std::endl;

            glfwSwapBuffers(window);

            t.time("Swap Buffers");

            glfwPollEvents();

            t.time("Poll Events");
            //putchar('\n');
            //framecount++;
            //printf("FPS: %lf\n", framecount / glfwGetTime());

        }
    }
};


int main() {

    printf("Working directory: ");
    system("pwd");
    int err = ma_engine_init(NULL, &soundengine);

    LS = luaL_newstate();
    luaL_openlibs(LS);

    #ifdef FLATPAK

    if (!std::filesystem::exists(std::filesystem::path(std::getenv("XDG_CONFIG_HOME")) / "block.glsl")) {
        std::filesystem::copy(std::filesystem::path("block.glsl"),std::filesystem::path(std::getenv("XDG_CONFIG_HOME")) / "block.glsl");
    }

    if (!std::filesystem::exists(std::filesystem::path(std::getenv("XDG_CONFIG_HOME")) / "settings.lua")) {
        std::filesystem::copy(std::filesystem::path("settings.lua"),std::filesystem::path(std::getenv("XDG_CONFIG_HOME")) / "settings.lua");
    }


    if (luaL_dofile(LS, (std::filesystem::path(std::getenv("XDG_CONFIG_HOME")) / "settings.lua").string().data()) != LUA_OK) {
        printf("Failed to open settings.lua");
        return 0;
    }

    #else
    if (luaL_dofile(LS, "settings.lua") != LUA_OK) {
        printf("Failed to open settings.lua");
        return 0;
    }
    #endif
    lua_getglobal(LS, "SFX");
    plays_sound = lua_toboolean(LS, -1);
    lua_pop(LS, 1);

    lua_getglobal(LS, "MUSIC");
    plays_music = lua_toboolean(LS, -1);
    lua_pop(LS, 1);




    Window W;

    W.loop();
    lua_close(LS);

    ma_engine_uninit(&soundengine);

}
