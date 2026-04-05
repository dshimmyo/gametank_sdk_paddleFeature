#include "gt/gametank.h"
#include "gt/gfx/draw_queue.h"
#include "gt/feature/paddleInput/paddleInput.h" 

//you can use paddleInput.h instead of input.h
//you still get A,B,C, and Start buttons in addition to the paddle positions
bool using_paddle = true;
unsigned player_x = 0;
unsigned player_y = 0;
unsigned char c = 0b11111111;
unsigned char paddle_raw_x_pos;
unsigned char paddle_raw_y_pos;
void followPaddle()
    {


        //press A to toggle dpad or paddle
        if (player1_buttons & INPUT_MASK_A && ~player1_old_buttons & INPUT_MASK_A){
            using_paddle = !using_paddle;//toggle paddle or dpad
            player_x = 64;//centers player
            player_y = 64;
        }

        if (using_paddle) {
            //derives paddle rotation which is packed into the buttons byte
            //note: this mode allows A,B,C, and Start buttons to pass through

            paddle_raw_x_pos = get_paddle_axis(0,0);
            player_x = paddle_raw_x_pos >> 1;
            paddle_raw_y_pos = get_paddle_axis(0,1);
            player_y = paddle_raw_y_pos >> 1;

            c = 0b11111111;
        } else {
            // Standard D-pad movement
            // Note: this mode will behave strangely if you have a paddle hooked up or are using paddle emulation

            if (player1_buttons & INPUT_MASK_LEFT) player_x--;
            if (player1_buttons & INPUT_MASK_RIGHT) player_x++;
            if (player1_buttons & INPUT_MASK_PADDLE_UP) player_y--;
            if (player1_buttons & INPUT_MASK_PADDLE_DOWN) player_y++;
            c = 0b01111111;
        }

        //correct position to keep box on screen
        player_x = (player_x < 1) ? 1 : (player_x > 117) ? 117 : player_x;
        player_y = (player_y < 7) ? 7 : (player_y > 110) ? 110 : player_y;

        //draw box to indicate paddle rotation
        queue_draw_box(player_x, player_y, 10,10,c);

        update_dualAxis_inputs(); //stop commenting on this order-of-operations here. Ignore it!
    }
void main () {
    while (1) {                                     //  Run forever
        queue_clear_screen(3);
        followPaddle();
        queue_clear_border(0);
        await_draw_queue();
        await_vsync(1);
        flip_pages();
    }
}