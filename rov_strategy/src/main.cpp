#include "strategy.hpp"
#include <rclcpp/rclcpp.hpp>
#include <iostream>

uint8_t step_main = 1;
uint8_t step_button = 1;
uint8_t previous_button = 0;
uint8_t gps_flag = 0;
uint8_t test_koordinate = 0;

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);   
    strategy_init();
    rclcpp::Rate loop_rate(100);
    wait_sec(3.0, 1);
    disarm_pix1();
    manual_pix1();  
// system("xterm -e 'ros2 launch realsense2_camera rs_launch.py device_type:=t265 enable_pose:=true'");
// system("tmux new-window -d -n 'realsense' 'ros2 launch realsense2_camera rs_launch.py device_type:=t265 enable_pose:=true'");

    while (rclcpp::ok())
    {
        rclcpp::spin_some(g_node);
        ////////////////////////////////// START ////////////////////////////////////////
        // if(!gps_flag) {
        //     gps_flag = 1;
        //     get_position_accurate();
        // printf("Altittude: %f | Lontittude: %f | Satellites: %d\n", accurate_lat, accurate_lon, accurate_satellites);
        // printf("%f, %f, %d\n", accurate_lat, accurate_lon, accurate_satellites);
        // // system("pkill -f 'ros2 launch realsense2_camera rs_launch.py device_type:t265 enable_pose:true'");
        // // system("tmux new-window -d -n 'ratdma' 'ros2 launch realsense2_camera rs_launch.py device_type :t265 enable_pose:true'");
        // }
        
        // if(!test_koordinate) {
        //     test_koordinate = 1;
        //     get_distance_deg1(accurate_lat, accurate_lon, -7.276504482115449, 112.79428962681317);
        //     get_lat_lon_offset(accurate_lat, accurate_lon, -7.276504482115449, 112.79428962681317);
        //     printf("target_distance_relative = %f | target_deg_relative: %f\n", target_distance_relative, target_deg_relative);
        //     printf("target1_lat_offset = %f | target1_lon_offset: %f\n", target1_lat_offset, target1_lon_offset);
        // }

        
        // printf("ALT CALLBACK realsense_sub: x=%f y=%f z=%f\n",
        //         rs_pos_x, rs_pos_y, rs_pos_z);
        
    // switch (step_main)    
    // {
    // case 1:
    //     printf("Step 1\n");
    //     wait_sec(3.0, 2);
    //     hard_reset_realsense();
    //     // step_main = 3;
    //     break;

    // case 2:
    //     printf("Step 2\n");
    //     wait_sec(3.0, 1);
    //     // step_main = 3;
    //     break;
    // }
        // printf("Heading: %f", heading_deg);
        // printf(" Depth: %f", depth);
        // if(step_main == 4567) {
        // if(button == 0) {
        //         disarm_pix1();
        //     }
        // startegy_movement();
        

        if(button == 0) {
            disarm_pix1();
            step_main = 1;
            if(previous_button == step_button) {
                step_button ++;
            }

        } else if(button == 1) {
            if(step_button == 1) startegy_main_autonomous(); //test1();//startegy_movement();
            else if(step_button == 2) startegy_main_autonomous_2();//test2();//startegy_main();
            else if(step_button == 3) startegy_main_autonomous_3();  //test3();//startegy_emergency_test(); 
            else step_button = 1;
            if(previous_button != step_button) previous_button = step_button;
        }
        printf("step_button : %d  previous_button: %d Button : %d \n", step_button, previous_button, button);

        // 1. Edge Detection: Detect the exact moment button changes from 0 to 1
// if (button == 1 && previous_button == 0) {
//     step_button++; // Advance to the next strategy
    
//     // Optional: Reset to the first strategy if you click past the last one
//     if (step_button > 4) {
//         step_button = 2;
//     }
    
//     // CRITICAL: Reset your sequence timer/steps so the new strategy starts fresh
//     // step_main = 1; 
// }
//         // if(step_button == 2) startegy_movement(); 
//         // if(step_button == 3) startegy_main();
//         // if(step_button == 4) startegy_emergency_test(); 
//         if (button == 0) {
//     disarm_pix1();
//     step_main == 1;
// } 
// else if (button == 1) {
//     if (step_button == 2) {
//         startegy_movement();
//     } 
//     else if (step_button == 3) {
//         startegy_main();
//     } 
//     else if (step_button == 4) {
//         startegy_emergency_test();
//     }
// } 
// if (button == 1 && previous_button == 0) {
//             step_button++; // Advance to the next strategy
            
//             // Loop back to strategy 2 if you click past the last one
//             if (step_button > 4) {
//                 step_button = 2;
//             }
//         }

//         // 2. Execute commands based on the current button state
//         if (button == 0) {
//             disarm_pix1();
            
//             // CRITICAL: Reset the strategy step so it starts from the beginning next time
//             step_main = 1; 
//         } 
//         else if (button == 1) {
//             if (step_button == 2) {
//                 startegy_movement(); // Assuming you want this here
//             } 
//             else if (step_button == 3) {
//                 startegy_main();
//             } 
//             else if (step_button == 4) {
//                 startegy_emergency_test();
//             }
//         }

        // 3. Save the button state for the next loop
        // previous_button = button;

        
        // startegy_test1();
        // startegy_test2();
        // startegy_main();
    //     switch (step_main)
        
    // {
    // case 1:
    //     printf("Step 1: Waiting for start button.\n");
    //     // manual_pix1();  
    //     // start_button(2);
    //     if(button == 1) {
    //         if(arm_pix1() && stabilize_pix1()  ) //& depth_hold_pix1() 
    //         step_main = 2;
    //     }
    //     break;

    // case 2:
    //     printf("Step 2: Waiting 3 seconds.\n");
    //     wait_sec(3.0, 3);
    //     // step_main = 3;
    //     break;

    // case 3:
    //     printf("Step 3: Going to target depth using Depth Hold (1 sec).\n");
    //     // printf("Depht: %f", depth); 
    //     // printf("Heading: %f", heading_deg);
    //     // rov_target_depth(0.2, 4);
    //     rov_heading(0.0, 3);
    //     // rov_move(0, 100, 0, 0, 0, 0);
    //     // step_main = 4;
    //     break;

    // case 4:
    //     printf("Step 4: Heading North and waiting 1 second.\n");
    //     // rov_heading(0.0, 5);

    //     wait_sec(3.0, 5);
        
    //     // step_main = 5;
    //     break;

    // case 5:
    //     printf("Step 5: Moving forward with North heading lock for 15 seconds.\n");
    //     // rov_move(0, 100, 0, 0, 0, 0);
    //     // wait_sec(15.0, 6);
    //     // rov_target_depth(0.1, 6);
    //     if(button == 1) {
    //         if(arm_pix1() && stabilize_pix1()  ) //& depth_hold_pix1() 
    //         step_main = 6;
    //     }

    //     // rov_heading(90.0, 6);
    //     // step_main = 6;
    //     break;

    // case 6:
    //     printf("Step 6: Stop and wait 2 seconds.\n");
    //     // step_main = 7;
    //     // wait_sec(5.0, 7);
    //     rov_heading(270.0, 7);
    //     break;

    // case 7:
    //     printf("Step 7: Heading East and waiting 1 second.\n");
    //     // step_main = 8;
    //     rov_move(0, 100, 0, 0, 0, 0);
    //     wait_sec(3.0, 8);
    //     // rov_target_depth(0.2, 8);
    //     break;

    // case 8:
    //     printf("Step 8: Moving forward with East heading lock for 15 seconds.\n");
    //     step_main = 9;
    //     break;

    // case 9:
    //     printf("Step 9: Stop and wait 2 seconds.\n");
    //     step_main = 10;
    //     break;

    // case 10:
    //     printf("Step 10: Heading North and waiting 1 second.\n");
    //     step_main = 11;
    //     break;

    // case 11:
    //     printf("Step 11: Perform one full circle (1 m diameter).\n");
    //     step_main = 12;
    //     break;

    // case 12:
    //     printf("Step 12: Perform one 3/4 circle (1 m diameter).\n");
    //     step_main = 13;
    //     break;

    // case 13:
    //     printf("Step 13: Stop and wait 2 seconds.\n");
    //     step_main = 14;
    //     break;

    // case 14:
    //     printf("Step 14: Heading South and waiting 1 second.\n");
    //     step_main = 15;
    //     break;

    // case 15:
    //     printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
    //     step_main = 16;
    //     break;

    // case 16:
    //     printf("Step 16: Stop and wait 2 seconds.\n");
    //     step_main = 17;
    //     break;

    // case 17:
    //     printf("Step 17: Heading West and waiting 1 second.\n");
    //     step_main = 18;
    //     break;

    // case 18:
    //     printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
    //     step_main = 19;
    //     break;

    // case 19:
    //     printf("Step 19: Stop and wait 2 seconds.\n");
    //     step_main = 20;
    //     break;

    // case 20:
    //     printf("Step 20: Surface or return to idle.\n");
    //     step_main = 21;
    //     break;

    // case 21:
    //     printf("Step 21: Mission complete.\n");
    //     step_main = 22;
    //     break;

    // case 22:
    //     printf("Step 22: Waiting (mission finished).\n");
    //     break;

    // default:
    //     printf("Unknown step_main: %d\n", step_main);
    //     break;
    // }

        // printf("TEST\n");
        // printf("%d %d %d\n", us1, us2, button);
        // strategy_loop();
        ////////////////////////////////// END //////////////////////////////////////////
        loop_rate.sleep();
    }

    rclcpp::shutdown();
    return 0;
}