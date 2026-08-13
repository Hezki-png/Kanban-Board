#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Kaban_Lib2.h"

int main(void){
    struct Board *mainBoard = PredefinedBoard(); //定义头指针管理看板
    char filename[MAX]; //用于存储用户输入的文件名
    int UserChoice;
    PrintAsciiArt();
    do {
        PrintMenu();
        if (scanf(" %d", &UserChoice) != 1) 
        {
            printf("Invalid input. Please enter a number.\n"); // flush the bad character(s) out of the buffer
            while (getchar() != '\n');
            UserChoice = 0; // reset to a safe default so the loop continues normally
            continue;
        }  
        switch (UserChoice) {
            case 1: //If User enters 1, display the board
                //function to display the board
                DisplayBoard(mainBoard);
                break;
            case 2: //If User enters 2, load the board from a file
                //function to load the board from a file  
                printf("Enter filename: ");
                scanf("%s", filename);
                LoadBoard(&mainBoard, filename);
                break;
            case 3://If User enters 3, edit the list
                //function to edit the list
                EditItem(mainBoard);
                break;
            case 4: //If User enters 4, edit the board
                // Code to edit the board
                EditBoard(&mainBoard);
                break;
            case 5: //If User enters 5, save the board to a file
                // Code to save the board to a file
                printf("Enter filename: ");
                scanf("%s", filename);
                SaveBoard(mainBoard, filename);
                break;
            case 6: //If User enter 6, end code
                printf("Quitting...\n");
                return 0;
            default:
                puts("Give number between 1 - 6");
        }
    } while(UserChoice != 6);
    return 0;
}
