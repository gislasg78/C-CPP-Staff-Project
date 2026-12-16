/* The purpose of this program is to create temporary files, rename them, and delete them—accepting, via the keyboard,
   the initial names and the new names to be assigned—before the files are permanently removed. */

/* Standard Work Libraries. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Symbolic Work Constants */
#define	V_MINUS_ONE	-1
#define	V_ONE		1
#define	V_ZERO		0

//Main function.
int main()
	{
		/* Preliminary Working Variables. */
		const char t_template[] = "_XXXXXX";

		char new_name[BUFSIZ] = {V_ZERO};
		memset(new_name, V_ZERO, sizeof(new_name));

		char old_name[BUFSIZ] = {V_ZERO};
		memset(old_name, V_ZERO, sizeof(old_name));

		/* Preliminary variables for data entry capture analysis. */
		int chars = V_ZERO;
		int fields = V_ZERO;
		int result = V_ZERO;

		/* Create a temporary file. */
		puts("Creating a temporary file.");
		printf("Enter a name file: ");

		chars = V_ZERO;
		if ((fields = scanf("%[^\n]%*c%n", old_name, &chars)) == V_ONE)
			{
				/* Display data entry validation. */
				printf("+ Chars:\t[%d].\n", chars);
				printf("+ Fields:\t[%d].\n", fields);

				/* Concatenate a character string with another string. */
				strcat(old_name, t_template);

				/* Create it! */
				if(((result = mkstemp(old_name)) == V_MINUS_ONE))
					{
						fputs("\nFile Error!\n", stderr);
						fprintf(stderr, "+ Error:\t[%d].\n", errno);
						fprintf(stderr, "+ Description:\t[%s].\n", strerror(errno));
						fprintf(stderr, "+ File:\t\t[%s].\n", old_name);
						perror("File creation error! ");
					}
				else
					{
						/* Creation successful. */
						printf("\nFile: [%s] created!\n", old_name);

						/* Rename a temporary file. */
						puts("\nRenaming a temporary file.");
						printf("Enter a name file: ");

						chars = V_ZERO;
						if ((fields = scanf("%[^\n]%*c%n", new_name, &chars)) == V_ONE)
							{
								/* Display data entry validation. */
								printf("+ Chars:\t[%d].\n", chars);
								printf("+ Fields:\t[%d].\n", fields);

								/* Rename it! */
								printf("\nRenaming file: [%s] to: [%s].\n", old_name, new_name);

								/* Verify whether the renaming is successful. */
								if(((result = rename(old_name, new_name)) == V_MINUS_ONE))
									{
										fputs("\nFile Error!\n", stderr);
										fprintf(stderr, "+ Error:\t[%d].\n", errno);
										fprintf(stderr, "+ Description:\t[%s].\n", strerror(errno));
										fprintf(stderr, "+ Files:\t\t[%s] : [%s].\n", old_name, new_name);
										perror("File renaming error! ");
									}
								else
									{
										/* File name changed successfully. */
										printf("\nFile: [%s] renamed to: [%s]!\n", old_name, new_name);

										/* Delete a temporary file. */
										printf("\nDeleting file: [%s].\n", new_name);

										/* Delete it! */
										if(((result = unlink(new_name)) == V_MINUS_ONE))
											{
												fputs("\nFile Error!\n", stderr);
												fprintf(stderr, "+ Error:\t[%d].\n", errno);
												fprintf(stderr, "+ Description:\t[%s].\n", strerror(errno));
												fprintf(stderr, "+ File:\t\t[%s].\n", new_name);
												perror("File deleting error! ");
											}
										else
											{
												printf("\nFile: [%s] deleted!\n", new_name);
											}
									}
							}
						else
							{
								fputs("\nFilename Error Capture!\n", stderr);
								fprintf(stderr, "Incorrect filename: [%s].\n", new_name);
							}
					}
			}
		else
			{
				fputs("\nFilename Error Capture!\n", stderr);
				fprintf(stderr, "Incorrect filename: [%s].\n", old_name);
			}

		/* Program termination messages. */
		printf("\nDone!\n");
		printf("This program has ended.\n");

		return V_ZERO;
	}
