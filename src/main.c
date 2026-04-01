#include "gt/gametank.h"
#include "gt/gfx/draw_queue.h"
#include "gt/feature/paddleInput/paddleInput.h" 

//you can use paddleInput.h instead of input.h
//you still get A,B,C, and Start buttons in addition to the paddle positions

void followPaddle()
    {
        //convert button bits to paddle rotation
        unsigned char paddle_pos = get_paddle_rotation(player1_buttons); //returns 0 for paddle left and 255 for paddle right

        //convert to screen coordinates
        unsigned char paddle_x = paddle_pos >> 1; 

        //draw box to indicate paddle rotation
        queue_draw_box(paddle_x, 64, 10,10,0b11111111);

        update_paddle_inputs(); //refresh button inputs (expanded list for paddle bits)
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