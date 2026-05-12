#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
int current_selection = 0;
int key_pressed = 0; //keycode of last pressed key
int player_amount = 0; //amount of players that will play
bool print_big_dices; //whether to print big dices or small dices

struct Player
{
	char name[17]; //max 16 characters and name[16] for '/0'
	int score[15]; //0-12 normal categories, 13 bonus, 14 total
	bool is_used[13]; //has the given category been used this game
	bool upper_section_bonus_added; //has the bonus for upper section been given
}
players[4];

void game_customization(); //only have to do this because of end_screen()

void print_options(int sizei, int sizej, char to_print[sizei][sizej]) //print options to choose
{ //I remember there being a way to not specify array size...
	for(int i=0; i<sizei; i++)
	{
		if(i == current_selection) //if currently selected, highlight that option
			printf("\x1B[7m%s\x1B[0m", to_print[i]);
		else
			printf("\x1B[37m%s", to_print[i]);
	}
}

int get_input() //get keycode
{
	int input;
	int temp = getch();
	if((temp == -32) || (temp == 224) || (temp == 0)) //check if the pressed key is "special"
		input = getch(); //if yes, get the actual input
	else
		input = temp;
	return input; //why is conio.h the only windows library able to get instant input in the big 2026???
}

int evaluate_input(int min, int max) //do something with the input
{ //this function sure as hell will cause problems later on...
	bool switch_dice1=false, switch_dice2=false, switch_dice3=false, switch_dice4=false, switch_dice5=false;
	bool reroll = false;
	bool end_turn = false;
	key_pressed = get_input(); //get keycode
	switch(key_pressed)
	{
		//menu selection
		case 72: //arrow down
			current_selection--;
			break;
		case 80: //arrow up
			current_selection++;
			break;
		case 75: //arrow left
			if(current_selection < 13)
				current_selection = current_selection - 7;
			else
				current_selection--;
			break;
		case 77: //arrow right;
			if(current_selection < 6)
				current_selection = current_selection + 7;
			if(current_selection > 12)
				current_selection++;
			break;
		//rerolls
		case 114: //r key
			reroll = true;
			break;
		case 82: //R key
			reroll = true;
			break;
		//dice keeping
		case 49: //1 key
			switch_dice1 = true;
			break;
		case 50: //2 key
			switch_dice2 = true;
			break;
		case 51: //3 key
			switch_dice3 = true;
			break;
		case 52: //4 key
			switch_dice4 = true;
			break;
		case 53: //5 key
			switch_dice5 = true;
			break;
		case 13: //enter key
			//check if end turn
			if(current_selection < 13)
			{
				end_turn = true;
				break;
			}
		
			//check which dice to keep
			if(current_selection == 13)
			{
				switch_dice1 = true;
				break;
			}
			if(current_selection == 14)
			{
				switch_dice2 = true;
				break;
			}
			if(current_selection == 15)
			{
				switch_dice3 = true;
				break;
			}
			if(current_selection == 16)
			{
				switch_dice4 = true;
				break;
			}
			if(current_selection == 17)
			{
				switch_dice5 = true;
				break;
			}
			break;
	}
	
	//make sure current_selection is kept in given limits;
	if(current_selection<min)
		current_selection=min;
	if(current_selection>max)
		current_selection=max;
	
	//check if player wanted to keep a dice
	if(switch_dice1)
		return 1;
	if(switch_dice2)
		return 2;
	if(switch_dice3)
		return 3;
	if(switch_dice4)
		return 4;
	if(switch_dice5)
		return 5;
	
	//check if player wanted a reroll
	if(reroll)
		return 6;
		
	//check if player's turn has ended
	if(end_turn)
		return 7;
	return 0;
}

void clear_screen()
{
	printf("\x1b[1J\x1B[1;1H"); //clear screen and set cursor to top left corner
}

void make_example_dices(int height, int width, char dices[5][height][width], int dice_val[5], bool big_dices) //makes printable exapmle dices
{
	if(big_dices == false) //print small dices
	{
		for(int i=0; i<6; i++)
		{
			dices[i][0][0]='\332';
			dices[i][0][1]='\304';
			dices[i][0][2]='\304';
			dices[i][0][3]='\304';
			dices[i][0][4]='\277';
			
			dices[i][1][0]='\263';
			dices[i][1][1]=' ';
			dices[i][1][2]=48+dice_val[i]; //middle is the value of the dice
			dices[i][1][3]=' ';
			dices[i][1][4]='\263';
			
			dices[i][2][0]='\300';
			dices[i][2][1]='\304';
			dices[i][2][2]='\304';
			dices[i][2][3]='\304';
			dices[i][2][4]='\331';
		}
	}
	else //print big dices
	{
		for(int i=0; i<6; i++)
		{
			dices[i][0][0]='\332'; //first row is the same for all
			for(int j=1; j<8; j++)
				dices[i][0][j]='\304';
			dices[i][0][8]='\277';
			
			switch(dice_val[i])
			{
				case 1:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][8]='\263';
					break;
				case 2:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 3:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 4:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 5:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 6:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][4]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][4]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
			}
			
			dices[i][4][0]='\300'; //last row is the same for all
			for(int j=1; j<8; j++)
				dices[i][4][j]='\304';
			dices[i][4][8]='\331';
		}
	}
}

void print_example_dices(bool big_dices) //prints example dices
{
	int height, width; //width and height of dices depending on the chosen setting
	int step_row, step_column; //
	if(big_dices == false)
	{
		height=3;
		width=5;
		step_row=7;
		step_column=6;
	}
	else
	{
		height=5;
		width=9;
		step_row=12;
		step_column=10;
	}
	
	int dice_val[6];
	for(int i=0; i<6; i++)
		dice_val[i]=i+1;
	
	char dices[6][height][width]; //contains 6 dice graphics
	make_example_dices(height, width, dices, dice_val, big_dices);
	
	for(int i=0; i<6; i++) //6 dices to print
	{
		printf("\x1B[%d;%dH", step_row, (step_column*i)+1); //where to print the top left corner of the next dice
		for(int j=0; j<height; j++) //how many rows to print
		{
			for(int k=0; k<width; k++) //how many columns to print
				printf("%c", dices[i][j][k]);
			printf("\n\x1B[%d;%dH", step_row+j+1, (step_column*i)+1); //go to the start of the line below	
		}
	}
	printf("\n");
}

void roll_dices(int dice_val[5], bool is_kept[5]) //roll dices and save their values
{
	srand(time(NULL));
	for(int i=0; i<5; i++)
		if(is_kept[i]==false) //if a dice is kept, don't reroll it
			dice_val[i]=rand()%6+1;
}

void print_players(int current_player) //prints players and their current score
{
	printf("\n");
	for(int i=0; i<player_amount; i++)
	{
		if(i == current_player)
			printf("\x1B[7m%s | %d\x1B[0m     ", players[i].name, players[i].score[14]);
		else
			printf("%s | %d     ", players[i].name, players[i].score[14]);
	}
	printf("\n");
}

void make_dices(int height, int width, char dices[5][height][width], int dice_val[5]) //makes printable dices
{
	if(print_big_dices == false) //print small dices
	{
		for(int i=0; i<5; i++)
		{
			dices[i][0][0]='\332';
			dices[i][0][1]='\304';
			dices[i][0][2]='\304';
			dices[i][0][3]='\304';
			dices[i][0][4]='\277';
			
			dices[i][1][0]='\263';
			dices[i][1][1]=' ';
			dices[i][1][2]=48+dice_val[i]; //middle is the value of the dice
			dices[i][1][3]=' ';
			dices[i][1][4]='\263';
			
			dices[i][2][0]='\300';
			dices[i][2][1]='\304';
			dices[i][2][2]='\304';
			dices[i][2][3]='\304';
			dices[i][2][4]='\331';
		}
	}
	else //print big dices
	{
		for(int i=0; i<5; i++)
		{
			dices[i][0][0]='\332'; //first row is the same for all
			for(int j=1; j<8; j++)
				dices[i][0][j]='\304';
			dices[i][0][8]='\277';
			
			switch(dice_val[i])
			{
				case 1:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][8]='\263';
					break;
				case 2:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 3:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 4:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 5:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][4]='o';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
				case 6:
					//second row
					dices[i][1][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][1][j]=' ';
					dices[i][1][2]='o';
					dices[i][1][4]='o';
					dices[i][1][6]='o';
					dices[i][1][8]='\263';
					//third row
					dices[i][2][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][2][j]=' ';
					dices[i][2][8]='\263';
					//fourth row
					dices[i][3][0]='\263';
					for(int j=1; j<8; j++)
						dices[i][3][j]=' ';
					dices[i][3][2]='o';
					dices[i][3][4]='o';
					dices[i][3][6]='o';
					dices[i][3][8]='\263';
					break;
			}
			
			dices[i][4][0]='\300'; //last row is the same for all
			for(int j=1; j<8; j++)
				dices[i][4][j]='\304';
			dices[i][4][8]='\331';
		}
	}
}

void print_dices(int dice_val[5], bool is_kept[5]) //prints dices
{
	int height, width; //width and height of dices depending on the chosen setting
	int step; //width of the dice + 1 space for printing side-by-side
	if(print_big_dices == false)
	{
		height=3;
		width=5;
		step=6;
	}
	else
	{
		height=5;
		width=9;
		step=10;
	}
	
	char dices[5][height][width]; //contains 5 dice graphics
	make_dices(height, width, dices, dice_val);
	
	for(int i=0; i<5; i++) //5 dices to print
	{
		printf("\x1B[12;%dH", (step*i)+1); //where to print the top left corner of the next dice
		for(int j=0; j<height; j++) //how many rows to print
		{
			if(current_selection-13 == i && is_kept[i] == true) //if the dice is currently selected and kept
			{
				for(int k=0; k<width; k++) //how many columns to print
					printf("\x1B[7m\x1B[2m%c\x1B[0m", dices[i][j][k]);
				printf("\n\x1B[%d;%dH", 12+j+1, (step*i)+1); //go to the start of the line below
			}
			else
			{
				if(current_selection-13 == i) //if the dice is currently selected
				{
					for(int k=0; k<width; k++) //how many columns to print
						printf("\x1B[7m%c\x1B[0m", dices[i][j][k]);
					printf("\n\x1B[%d;%dH", 12+j+1, (step*i)+1); //go to the start of the line below
				}
				else
				{
					if(is_kept[i] == true) //if the dice is kept
					{
						for(int k=0; k<width; k++) //how many columns to print
							printf("\x1B[2m%c\x1B[0m", dices[i][j][k]);
						printf("\n\x1B[%d;%dH", 12+j+1, (step*i)+1); //go to the start of the line below
					}
					else
					{
						for(int k=0; k<width; k++) //how many columns to print
							printf("%c", dices[i][j][k]);
						printf("\n\x1B[%d;%dH", 12+j+1, (step*i)+1); //go to the start of the line below
					}
				}
			}
		}
	}
	printf("\n");
}

void print_categories(int current_player) //prints categories and players score next to it
{
	char categories[13][32]; //array with all chooseable categories
	strcpy(categories[0],"1. Ones  ");
	strcpy(categories[1],"2. Twos  ");
	strcpy(categories[2],"3. Threes");
	strcpy(categories[3],"4. Fours ");
	strcpy(categories[4],"5. Fives ");
	strcpy(categories[5],"6. Sixes ");
	strcpy(categories[6],"7. Chance");
	strcpy(categories[7],"8. Three of a kind");
	strcpy(categories[8],"9. Four of a kind ");
	strcpy(categories[9],"10. Full house    ");
	strcpy(categories[10],"11. Small straight");
	strcpy(categories[11],"12. Large straight");
	strcpy(categories[12],"13. Yahtzee       ");
		
	for(int i=0; i<7; i++) //print upper section
	{
		if(i == current_selection && players[current_player].is_used[i] == true) //if currently selected, but already used this game
			printf("\x1B[7m\x1B[2m%s | %d\x1B[0m\n", categories[i], players[current_player].score[i]);
		else
		{
			if(i == current_selection) //if currently selected, highlight that option
				printf("\x1B[7m%s\x1B[0m\n", categories[i]);
			else
			{
				if(players[current_player].is_used[i] == true) //if already used this game
					printf("\x1B[2m%s | %d\x1B[0m\n", categories[i], players[current_player].score[i]);
				else
					printf("\x1B[37m%s\n", categories[i]);
			}
		}
	}
	
	int up_sect_result=0; //check for bonus for upper section result
	for(int i=0; i<6; i++)
		up_sect_result += players[current_player].score[i];
	if(up_sect_result >= 63)
		printf("Upper section bonus: 35");
	else
		printf("Upper section bonus: 0");
	
	//print lower section to the right of the upper section
	printf("\x1B[3;1H"); //move cursor to the top left corner and 2 down
	printf("\x1B[24C"); //move cursor 24 times to the right
	for(int i=7; i<13; i++) 
	{
		if(i == current_selection && players[current_player].is_used[i] == true) //if currently selected, but already used this game
			printf("\x1B[7m\x1B[2m%s | %d\x1B[0m\n", categories[i], players[current_player].score[i]);
		else
		{
			if(i == current_selection) //if currently selected, highlight that option
				printf("\x1B[7m%s\x1B[0m\n", categories[i]);
			else
			{
				if(players[current_player].is_used[i] == true) //if already used this game
					printf("\x1B[2m%s | %d\x1B[0m\n", categories[i], players[current_player].score[i]);
				else
					printf("\x1B[37m%s\n", categories[i]);
			}
		}
		printf("\x1B[24C");
	}

	printf("\n\n\n"); //make a small gap before printing dices
}

void check_amount_of_same_dice(int dice_value[5], int amount_of_same_dice[6]) //checker for amount of ones, two etc, rolled
{
	//for each 5 dices check which number it has and increse it by one
	//dice_value[i]-1, because 1 -> [0], 2 -> [1], etc.
	for(int i=0; i<5; i++)
		amount_of_same_dice[dice_value[i]-1]++;
}

bool yahtzee_checker(int dice_value[5]) //checks if player rolled a yahtzee
{
	for(int i=0; i<4; i++)
    {
        if(dice_value[i]!=dice_value[i+1])
            return false;
    }
    return true;
}

int points_adder(int current_player, int dice_value[5]) //adds points after the player has selected a category
{
	int temp_score=0; //points to add to total
	int temp_bonus=0; //bonus points to add to total
	int upper_section_bonus_check=0; //variable for upper section bonus check
	//int sorted_dice[5]; //sorted values of the dices, which I would use but this code hates sorted dices for some reason
	int amount_of_same_dice[6]={0}; //how many ones, twos etc. has been rolled
	//check if player selected an already used option
	if(players[current_player].is_used[current_selection] == true)
		return 1;
	
	switch(current_selection) //point adder logic for each category
	{
		case 0: //ones
			//add one point for each dice with one rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==1)
					temp_score+=1;
			break;
		case 1: //twos
			//add two points for each dice with two rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==2)
					temp_score+=2;
			break;
		case 2: //threes
			//add three points for each dice with three rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==3)
					temp_score+=3;
			break;
		case 3: //fours
			//add four points for each dice with four rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==4)
					temp_score+=4;
			break;
		case 4: //fives
			//add five points for each dice with five rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==5)
					temp_score+=5;
			break;
		case 5: //sixes
			//add six points for each dice with six rolled
			for(int i=0; i<5; i++)
				if(dice_value[i]==6)
					temp_score+=6;
			break;
		case 6: //chance
			//sum of all dices
			for(int i=0; i<5; i++)
				temp_score+=dice_value[i];
			break;
		case 7: //three of a kind
			//sum of all dices if at least 3 dices have the same number, else 0
			check_amount_of_same_dice(dice_value, amount_of_same_dice);
			for(int i=0; i<6; i++)
			{
				if(amount_of_same_dice[i] >= 3)
				{
					for(int j=0; j<5; j++)
						temp_score+=dice_value[j];
					break; //exit out of the outer loop after finding three of a kind and adding score
				}
			}
			break;
		case 8: //four of a kind
			//sum of all dices if at least 4 dices have the same number, else 0
			check_amount_of_same_dice(dice_value, amount_of_same_dice);
			for(int i=0; i<6; i++)
			{
				if(amount_of_same_dice[i] >= 4)
				{
					for(int j=0; j<5; j++)
						temp_score+=dice_value[j];
					break; //exit out of the outer loop after finding four of a kind and adding score
				}
			}
			break;
		case 9: //full house
			//25 points if there are 2 dices with the same number and 3 dices with another number, else 0
			check_amount_of_same_dice(dice_value, amount_of_same_dice);
			for(int i=0; i<6; i++)
			{
				if(amount_of_same_dice[i]==2) //look for 2 of the same dice
				{
					for(int j=0; j<6; j++)
					{
						if(amount_of_same_dice[j]==3) //look for 3 of the same dice
						{
							temp_score=25;
							break;
						}
					}
					break;
				}
			}
			break;
		case 10: //small straight
			//30 points if 1-2-3-4 or 2-3-4-5 or 3-4-5-6, else 0
			//sorting and checking the values of each sorted dice sometimes doesn't work for reasons only God knows
			//this might also be the worst code I've ever written
			check_amount_of_same_dice(dice_value, amount_of_same_dice);
			//check for 1-2-3-4
			if
			(
				(amount_of_same_dice[0] == 1 || amount_of_same_dice[0] == 2)
				&&
				(amount_of_same_dice[1] == 1 || amount_of_same_dice[1] == 2)
				&&
				(amount_of_same_dice[2] == 1 || amount_of_same_dice[2] == 2)
				&&
				(amount_of_same_dice[3] == 1 || amount_of_same_dice[3] == 2)
			)
				temp_score=30;
			else
			{
				//check for 2-3-4-5
				if
				(
					(amount_of_same_dice[1] == 1 || amount_of_same_dice[1] == 2)
					&&
					(amount_of_same_dice[2] == 1 || amount_of_same_dice[2] == 2)
					&&
					(amount_of_same_dice[3] == 1 || amount_of_same_dice[3] == 2)
					&&
					(amount_of_same_dice[4] == 1 || amount_of_same_dice[4] == 2)
				)
					temp_score=30;
				else
				{
					//check for 3-4-5-6
					if
					(
						(amount_of_same_dice[2] == 1 || amount_of_same_dice[2] == 2)
						&&
						(amount_of_same_dice[3] == 1 || amount_of_same_dice[3] == 2)
						&&
						(amount_of_same_dice[4] == 1 || amount_of_same_dice[4] == 2)
						&&
						(amount_of_same_dice[5] == 1 || amount_of_same_dice[5] == 2)
					)
						temp_score=30;
				}
			}
			break;
		case 11: //large straight
			//40 points if 1-2-3-4-5 or 2-3-4-5-6, else 0
			//sorting and checking the values of each sorted dice doesn't work for reasons only God knows
			check_amount_of_same_dice(dice_value, amount_of_same_dice);
			if
			(
				(amount_of_same_dice[0]==1 && amount_of_same_dice[1]==1 && amount_of_same_dice[2]==1 && amount_of_same_dice[3]==1 && amount_of_same_dice[4]==1)
				||
				(amount_of_same_dice[1]==1 && amount_of_same_dice[2]==1 && amount_of_same_dice[3]==1 && amount_of_same_dice[4]==1 && amount_of_same_dice[5]==1)
			)
				temp_score=40;
			break;
		case 12: //yahtzee
			//50 points if 5 dices have the same number, else 0
			if(yahtzee_checker(dice_value)==true)
				temp_score=50;
			break;
	}
	
	//upper section bonus check
	if(players[current_player].upper_section_bonus_added == false)
	{
		for(int i=0; i<6; i++) //sum scores from upper section
			upper_section_bonus_check += players[current_player].score[i];
			
		if(upper_section_bonus_check >= 63) //add bonus if upper section has 63 or more points
		{
			temp_bonus += 35;
			players[current_player].upper_section_bonus_added = true; //don't add it again
		}
	}
	
	//yahtzee bonus check
	if
	(
		(yahtzee_checker(dice_value)==true) //yahtzee
		&&
		(players[current_player].score[12] == 50) //yahtzee already scored and not 0
	)
		temp_bonus += 100;
	
	//add temp score to player score
	players[current_player].score[current_selection] = temp_score;
	//mark the category as already selected
	players[current_player].is_used[current_selection] = true;
	//add bonus score to score[13]
	players[current_player].score[13] += temp_bonus;
	//add total score to score[14]
	players[current_player].score[14] += temp_score + temp_bonus;
	return 0;
}

void print_scores() //prints final scores of all players
{
	int winning_player = 0;

	//check which player has the highest score
	for(int i=1; i<player_amount; i++)
	{
		if(players[winning_player].score[14]<players[i].score[14])
			winning_player = i;
	}
	
	printf("%s WINS!", players[winning_player].name);
	
	//print results of every player side-by-side
	for(int i=0; i<player_amount; i++)
	{
		printf("\x1B[3;1H"); //move cursor to the top left corner and 2 down
		printf("\x1B[%dC%s\n", 24*i, players[i].name);
		printf("\x1B[%dCScore: %d\n", 24*i, players[i].score[14]-players[i].score[13]);
		printf("\x1B[%dCBonus Score: %d\n", 24*i, players[i].score[13]);
		printf("\x1B[%dCTotal Score: %d\n", 24*i, players[i].score[14]);
	}
	printf("\n");
}

void end_screen()
{
	char menu_options[2][16]; //array with all menu entries
	strcpy(menu_options[0],"Play again\n");
	strcpy(menu_options[1],"Exit\n");
	current_selection = 0;
	print_scores();
	do
	{
		print_scores();
		printf("What would you like to do?\n");
		print_options(2, 16, menu_options);
		printf("\nSelect with arrows and confirm with enter.\n");
		evaluate_input(0, 1);
		clear_screen();
	}
	while(key_pressed != 13); //do loop while player hasn't selected an option
	if(current_selection == 0)
	{
		clear_screen();
		game_customization();
	}
}

void game() //main screen with categories, dices, player names etc.
{
	int current_round=0, rerolls_left, decision;
	int dice_value[5]; //contains usable values of dices
	bool is_kept[5]; //is the current dice selected to not be rerolled
	bool next_player; //if set to true, next player will start their round after this turn
	while(current_round<13)
	{
		for(int i=0; i<player_amount; i++) //let each player play in a given round
		{
			current_selection=0;
			rerolls_left=2;
			for(int i=0; i<5; i++)
				is_kept[i] = false;
			next_player = false;
			printf("Round %d/13\n\n", current_round+1);
			print_categories(i);
			roll_dices(dice_value, is_kept);
			print_dices(dice_value, is_kept);
			printf("rerolls left: %d\n", rerolls_left);
			print_players(i);
			while(!next_player)
			{
				decision=evaluate_input(0, 17);
				switch(decision)
				{
					case 1: //switch kept status of dice 1
						is_kept[0]=!is_kept[0];
						break;
					case 2: //switch kept status of dice 2
						is_kept[1]=!is_kept[1];
						break;
					case 3: //switch kept status of dice 3
						is_kept[2]=!is_kept[2];
						break;
					case 4: //switch kept status of dice 4
						is_kept[3]=!is_kept[3];
						break;
					case 5: //switch kept status of dice 5
						is_kept[4]=!is_kept[4];
						break;
					case 6: //reroll
						if(rerolls_left > 0)
						{
							roll_dices(dice_value, is_kept);
							rerolls_left--;
						}
						printf("rerolls left: %d\n", rerolls_left);
						break;
					case 7: //next player
						if(points_adder(i, dice_value)==0)
							next_player = true;
						break;
				}
				
				clear_screen();
				if(decision != 7 || next_player == false)
				{
					printf("Round %d/13\n\n", current_round+1);
					print_categories(i);
					print_dices(dice_value, is_kept);+
					printf("rerolls left: %d\n", rerolls_left);
					print_players(i);
				}
			}
		}
		current_round++;
	}
	end_screen();
}

void game_customization() //choose amount of players and their names
{
	int temp=0;
	do //ask how many players will play until correct input is received
	{
		printf("How many players will play?\n");
		printf("Choose and confirm with enter (1-4): ");
		temp=scanf("%d", &player_amount);
		if(temp==0 || (player_amount<1 || player_amount>4))
			fflush(stdin);
		clear_screen();
	}
	while(temp==0 || (player_amount<1 || player_amount>4));
	fflush(stdin);
	
	clear_screen();
	for(int i=0; i<player_amount; i++) //ask for each player's name
	{
		printf("Name of player %d (default is Player %d, 16 characters max): ", i+1, i+1);
		fgets(players[i].name, 17, stdin);
		fflush(stdin);
		if(strlen(players[i].name) == 1) //if no name given, use default
			sprintf(players[i].name, "Player %d", i+1);
		for(int j=0; j<15; j++) //zero the score array
			players[i].score[j]=0;
		for(int j=0; j<13; j++) //"zero" the is_used array
			players[i].is_used[j]=false;
		players[i].upper_section_bonus_added=false; //"zero" bonus for upper section
		clear_screen();
	}
	
	clear_screen();
	//ask if the player wants small or big dices
	char menu_options[2][16]; //array with all menu entries
	strcpy(menu_options[0],"Small\n");
	strcpy(menu_options[1],"Large");
	current_selection = 0;
	do
	{
		printf("Which dice style do you want to use?\n");
		print_options(2, 16, menu_options);
		printf("\nSelect with arrows and confirm with enter.\n\n");
		printf("Small dices:\n");
		print_example_dices(false);
		printf("Big dices:\n");
		print_example_dices(true);
		evaluate_input(0, 1);
		clear_screen();
	}
	while(key_pressed != 13); //do loop while player hasn't selected an option
	if(current_selection == 0)
		print_big_dices = false;
	else
		print_big_dices = true;
	game();
}

int main()
{
	char menu_options[2][16]; //array with all menu entries
	strcpy(menu_options[0],"Start game\n");
	strcpy(menu_options[1],"Exit\n");
	do
	{
		printf("Welcome to YahtzeeCMD!\n\n");
		print_options(2, 16, menu_options);
		printf("\nSelect with arrows and confirm with enter.\n");
		evaluate_input(0, 1);
		clear_screen();
	}
	while(key_pressed != 13); //do loop while player hasn't selected an option
	if(current_selection == 0)
	{
		clear_screen();
		game_customization();
	}
	return 0;
}
