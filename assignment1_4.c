#include <stdio.h>

int main(void)
{
 int a, b, n;
 int i;
 int digit = 0;
 int remainder;

 scanf("%d %d %d", &a, &b, &n);

 remainder = a % b; /* the remainder dividing a by b */

 /* Repeat n times: generate the next decimal digit from the remainder */
 for ( i = 1; i <= n; i++ )
 {
  remainder = remainder * 10; /* move the decimal part one place to the right */
  digit = remainder / b; /* This decimal digit is the quotient of remainder / b */
  remainder = remainder % b; /* update the remainder for the next iteration */ 
 }

 printf("%d\n", digit);

 return 0;
}