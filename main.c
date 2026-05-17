//AXI GPIO driver
#include "xgpio.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "stdio.h"
#include "PmodKYPD.h"
#include "sleep.h"

#define DEFAULT_KEYTABLE "0FED789C456B123A"

PmodKYPD kypd;

int read_pc_choice();
int read_kypd_choice();
void print_choice_name(int choice);

int main()
{
	XGpio gpio;
	u32 led;
	int pc_choice, kypd_choice;
	int pc_wins = 0;

	XGpio_Initialize(&gpio, XPAR_XGPIO_0_BASEADDR);

	XGpio_SetDataDirection(&gpio, 2, 0x00000000);
	XGpio_SetDataDirection(&gpio, 1, 0xFFFFFFFF);

	KYPD_begin(&kypd, XPAR_PMODKYPD_0_BASEADDR);
	KYPD_loadKeyTable(&kypd, (u8*) DEFAULT_KEYTABLE);

	xil_printf("\r\nRock Paper Scissors");
	xil_printf("\r\nPC: 1 = rock, 2 = paper, 3 = scissors");
	xil_printf("\r\nKeypad: 2 = rock, 5 = paper, 8 = scissors\r\n");

	while (1)
	{
		pc_choice = read_pc_choice();
		xil_printf("\r\nPC chose: ");
		print_choice_name(pc_choice);

		kypd_choice = read_kypd_choice();
		xil_printf("\r\nFPGA chose: ");
		print_choice_name(kypd_choice);

		xil_printf("\r\n");

		if (pc_choice == kypd_choice)
		{
			xil_printf("\r\nTie! ");
			print_choice_name(pc_choice);
			xil_printf(" = ");
			print_choice_name(kypd_choice);
			led = 0x00000000;
			pc_wins = 0;
		}
		else if (((pc_choice - kypd_choice + 3) % 3) == 1)
		{
			xil_printf("\r\nPC won! ");
			print_choice_name(pc_choice);
			xil_printf(" > ");
			print_choice_name(kypd_choice);
			pc_wins = 1;
			led = 0x00000000;
		}
		else
		{
			xil_printf("\r\nFPGA won! ");
			print_choice_name(kypd_choice);
			xil_printf(" > ");
			print_choice_name(pc_choice);
			pc_wins = 0;
			led = 0xFFFFFFFF;
		}

		XGpio_DiscreteWrite(&gpio, 2, led);

		xil_printf("\r\nPC wins state: %08x\r\n", pc_wins);
	}
}

int read_pc_choice()
{
	xil_printf("\r\nPlayer 1 (terminal), enter 1, 2, or 3: ");
	char a;
	int choice = 0;

	while (1)
	{
		a = inbyte();

		if (a >= '1' && a <= '3')
		{
			choice = a - '0';
			xil_printf("%c", a);
			break;
		}
	}

	return choice;
}

int read_kypd_choice()
{
	xil_printf("\r\nPlayer 2 (keypad), press 2 (rock), 5 (paper), or 8 (scissors): ");
	u16 keystate;
	XStatus status, last_status = KYPD_NO_KEY;
	u8 key, last_key = 'x';
	int choice = 0;

	while (1)
	{
		keystate = KYPD_getKeyStates(&kypd);
		status = KYPD_getKeyPressed(&kypd, keystate, &key);

		if (status == KYPD_SINGLE_KEY
			&& (status != last_status || key != last_key))
		{
			if (key == '2') {
				choice = 1; // rock
				xil_printf("2");
				usleep(200000);
				break;
			}
			else if (key == '5') {
				choice = 2; // paper
				xil_printf("5");
				usleep(200000);
				break;
			}
			else if (key == '8') {
				choice = 3; // scissors
				xil_printf("8");
				usleep(200000);
				break;
			}
		}

		last_status = status;
		last_key = key;
	}

	return choice;
}

void print_choice_name(int choice)
{
	if (choice == 1)
		xil_printf("rock");
	else if (choice == 2)
		xil_printf("paper");
	else if (choice == 3)
		xil_printf("scissors");
}