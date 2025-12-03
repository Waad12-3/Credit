#include <cs50.h>
#include <stdio.h>
#include <string.h>

long credit;
int main(void)
{
    do
    {
        credit = get_long("Number:");
    }
    while (credit < 0);

    // Calculate checksum
    int sum_1 = 0;
    int sum_2 = 0;
    long x = credit;
    int checksum = 0;
    int mod_1;
    int mod_2;
    int d_1;
    int d_2;

    do
    {
        // Remove last digit and add to sum1
        mod_1 = x % 10;
        x /= 10;
        sum_1 += mod_1;
        // Remove second last digit
        mod_2 = x % 10;
        x /= 10;
        // Double second last digit and add digits to sum2
        mod_2 *= 2;
        d_1 = mod_2 % 10;
        d_2 = mod_2 / 10;
        sum_2 += d_1 + d_2;
    }
    while (x > 0);
    checksum = sum_1 + sum_2;
    // Next check Luhn Algorithm
    if (checksum % 10 != 0)
    {
        printf("INVALID\n");
        return 0;
    }
    // Get starting digits
    long start = credit;
    do
    {
        start /= 10;
    }
    while (start > 100);
    char creditArray[20];
    snprintf(creditArray, sizeof(creditArray), "%ld", credit);

    long creditlength = strlen(creditArray);

    // Next check starting digits for the card type
    if ((start / 10 == 3) && (start % 10 == 4 || start % 10 == 7) && (creditlength == 15) )
    {
        printf("AMEX\n");
    }
    else if ((start / 10 == 5) && (0 < start % 10 && start % 10 < 6) && (creditlength == 16))
    {
        printf("MASTERCARD\n");
    }
    else if ((start / 10 == 4) && (creditlength == 13 || creditlength == 16))
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
    }
}
