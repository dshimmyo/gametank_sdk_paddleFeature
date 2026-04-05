#include "../../input.h"
#include "paddleInput.h"
#include "../../../gen/modules_enabled.h"
#include "../../gametank.h"

#ifdef ENABLE_MODULE_PADDLEINPUT

int player1_alt_buttons, player2_alt_buttons; //dual axis support

#pragma optimize (push, off)
void update_paddle_inputs(){
    char inputsA, inputsB;
    inputsA = *gamepad_2;
    inputsA = *gamepad_1;
    inputsB = *gamepad_1;

    player1_old_buttons = player1_buttons;
    player1_buttons = ~((((int) inputsB) << 8) | inputsA);
    player1_buttons &= INPUT_MASK_PADDLE_ALL_KEYS;
    player1_new_buttons = player1_buttons & ~player1_old_buttons;

    inputsA = *gamepad_2;
    inputsB = *gamepad_2;
    player2_old_buttons = player2_buttons;
    player2_buttons = ~((((int) inputsB) << 8) | inputsA);
    player2_buttons &= INPUT_MASK_PADDLE_ALL_KEYS;
    player2_new_buttons = player2_buttons & ~player2_old_buttons;
}
void update_dualAxis_inputs(){
    char inputsA, inputsB, inputsA_alt, inputsB_alt;
    char axisSelect_0, axisSelect_1;
    int first_buttons, second_buttons;

    inputsA = *gamepad_2;//reset port 1
    inputsA = *gamepad_1;//first read select low
    inputsB = *gamepad_1;//second read select high
    inputsA_alt = *gamepad_1;//third read select low
    inputsB_alt = *gamepad_1;//fourth read select high


    player1_old_buttons = player1_buttons; //backup previous value
    
    //over-engineered to not make assumptions on C button status

    first_buttons = ~((((int) inputsB) << 8) | inputsA);//capture first grouping
    second_buttons = ~((((int) inputsB_alt) << 8) | inputsA_alt);//capture second grouping

    axisSelect_0 = first_buttons & INPUT_MASK_PADDLE_C;
    axisSelect_1 = second_buttons & INPUT_MASK_PADDLE_C;

    if (axisSelect_0){
        player1_buttons = second_buttons;
        player1_alt_buttons = first_buttons;
    } else {//fallback on first grouping
        player1_buttons = first_buttons;
        if (axisSelect_1) player1_alt_buttons = second_buttons;//leaves untouched if select not 1
    }

    player1_buttons &= INPUT_MASK_PADDLE_ALL_KEYS;
    player1_new_buttons = player1_buttons & ~player1_old_buttons;
    
    //player 2

    inputsA = *gamepad_2;
    inputsB = *gamepad_2;
    inputsA_alt = *gamepad_2;//third read select low
    inputsB_alt = *gamepad_2;//fourth read select high

    player2_old_buttons = player2_buttons;

    first_buttons = ~((((int) inputsB) << 8) | inputsA);//capture first grouping
    second_buttons = ~((((int) inputsB_alt) << 8) | inputsA_alt);//capture second grouping

    axisSelect_0 = first_buttons & INPUT_MASK_PADDLE_C;
    axisSelect_1 = second_buttons & INPUT_MASK_PADDLE_C;

    if (axisSelect_0){
        player2_buttons = second_buttons;
        player2_alt_buttons = first_buttons;
    } else {//fallback on first grouping
        player2_buttons = first_buttons;
        if (axisSelect_1) player2_alt_buttons = second_buttons;//leaves untouched if select not 1
    }

    player2_buttons &= INPUT_MASK_PADDLE_ALL_KEYS;
    player2_new_buttons = player2_buttons & ~player2_old_buttons;

}
#pragma optimize (pop)

unsigned char get_paddle_rotation(char port) {
    unsigned char result = 0;
    int _player_buttons;

    if (port==1) _player_buttons = player2_buttons;
    else _player_buttons = player1_buttons;//fallback to player 1 at port 0

    if (_player_buttons & INPUT_MASK_PADDLE_UP) result |= (1 << 0);
    if (_player_buttons & INPUT_MASK_PADDLE_DOWN) result |= (1 << 1);
    if (_player_buttons & INPUT_MASK_PADDLE_LEFT) result |= (1 << 2);
    if (_player_buttons & INPUT_MASK_PADDLE_RIGHT) result |= (1 << 3);
    if (_player_buttons & INPUT_MASK_PADDLE_X) result |= (1 << 4);
    if (_player_buttons & INPUT_MASK_PADDLE_Y) result |= (1 << 5);
    if (_player_buttons & INPUT_MASK_PADDLE_Z) result |= (1 << 6);
    if (_player_buttons & INPUT_MASK_PADDLE_MODE) result |= (1 << 7);

    return ~result;//invert result
}

unsigned char get_paddle_axis(char port, char axis){
    unsigned char result = 0;
    int _player_buttons;

    if (axis == 0) {
        _player_buttons = (port == 0) ? player1_buttons : player2_buttons;
    } else {
        _player_buttons = (port == 0) ? player1_alt_buttons : player2_alt_buttons;
    }

    //if (port==1) _player_buttons = player2_alt_buttons;
    //else 
    // _player_buttons = player1_alt_buttons;//fallback to player 1 at port 0

    if (_player_buttons & INPUT_MASK_PADDLE_UP) result |= (1 << 0);
    if (_player_buttons & INPUT_MASK_PADDLE_DOWN) result |= (1 << 1);
    if (_player_buttons & INPUT_MASK_PADDLE_LEFT) result |= (1 << 2);
    if (_player_buttons & INPUT_MASK_PADDLE_RIGHT) result |= (1 << 3);
    if (_player_buttons & INPUT_MASK_PADDLE_X) result |= (1 << 4);
    if (_player_buttons & INPUT_MASK_PADDLE_Y) result |= (1 << 5);
    if (_player_buttons & INPUT_MASK_PADDLE_Z) result |= (1 << 6);
    if (_player_buttons & INPUT_MASK_PADDLE_MODE) result |= (1 << 7);

    return ~result;//invert result
    
}


#endif