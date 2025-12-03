#include <stdio.h>
double calculateRepayment(double loan, double interestRate, int years) 
{
    if (loan <= 0 || years == 0) {
        printf("Loan fully repaid or no years left.\n");
        return 0;
    }
double interest = loan * interestRate;      
    double installment = 30000;                 
    double remainingLoan = loan + interest - installment;
    if (remainingLoan < 0) 
        remainingLoan = 0;
    printf("Year %d: Remaining loan = %.2f\n", years, remainingLoan);
    double thisYearPayment = installment + interest;
    return thisYearPayment +  calculateRepayment(remainingLoan, interestRate, years - 1);
}
int main() 
{
    double loan = 100000;
    double interestRate = 0.05;   
    int years = 3;
    double total = calculateRepayment(loan, interestRate, years);
    printf("\nTotal repayment over %d years = %.2f\n", years, total);
 return 0;
}
