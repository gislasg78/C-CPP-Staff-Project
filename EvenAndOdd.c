/* The purpose of this program is to determine whether an entered integer
   is even or odd by performing a bitwise logical operation. */

/* Standard Work Libraries. */
#include <stdint.h>
#include <stdio.h>

/* Symbolic Work Constants. */
#define V_ONE   1
#define V_ZERO  0

//Main function.
int main()
	{
		/* Preliminary Working Variables. */
		int int_chars = V_ZERO;
		int int_fields = V_ZERO;
		int32_t number = V_ZERO;

		/* Initial Header Messages. */
		printf("Even and odd numbers.\n");
		printf("+ Enter a number: ");

		/* Validation of input captured from the keyboard. */
		if ((int_fields = scanf("%d%n", &number, &int_chars)) == V_ONE)
			{
				/* Captured value messages. */
				printf("'\nCaptured Values.\n");
				printf("+ Fields:\t[%d].\n", int_fields);
				printf("+ Chars:\t[%d].\n", int_chars);

				/* Results of the 'AND' Boolean operation. */
				printf("\nResults.\n");
				printf("+ Number: [%d] is [%s].\n", number, (number & V_ONE) ? "Odd" : "Even");
			}
		else
			{
				fputs("\nIncorrect entry!\n", stderr);
				fprintf(stderr, "Invalid captured value.\n");
			}

		/* Program termination messages. */
		printf("\nDone!\n");
		printf("This program has ended.\n");

		return V_ZERO;
	}
