#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
typedef struct {
    char name[80];
    int year, month, day;
    int shelf_days;
    double price;
    char series[32];
} Product;

static int month_days(int year, int month)
{
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        return 29;
    return days[month - 1];
}

static int valid_date(int year, int month, int day)
{
    return year >= 1 && year <= 9999 && month >= 1 && month <= 12 &&
           day >= 1 && day <= month_days(year, month);
}

static int read_product(Product *p)
{
    puts("Название (одно слово), дата ГГГГ-ММ-ДД, срок в сутках, цена, серия:");
    return scanf("%79s%d-%d-%d%d%lf%31s", p->name, &p->year, &p->month,
                 &p->day, &p->shelf_days, &p->price, p->series) == 7 &&
           valid_date(p->year, p->month, p->day) && p->shelf_days >= 0 && p->price >= 0;
}

static long long day_number(int year, int month, int day)
{
    int years = year - 1;
    long long result = 365LL * years + years / 4 - years / 100 + years / 400 + day;
    for (int m = 1; m < month; m++) result += month_days(year, m);
    return result;
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    int year, month, day, found = 0;
    Product items[3];
    puts("Введите дату проверки в формате ГГГГ-ММ-ДД:");
    if (scanf("%d-%d-%d", &year, &month, &day) != 3 || !valid_date(year, month, day)) return 1;
    long long today = day_number(year, month, day);
    for (int i = 0; i < 3; i++)
        if (!read_product(&items[i])) return 1;
    for (int i = 0; i < 3; i++) {
        Product p = items[i];
        long long start = day_number(p.year, p.month, p.day);
        long long remaining = start + p.shelf_days - today;
        if (start <= today && remaining >= 0 && remaining <= 5) {
            printf("%s (%s): осталось %lld сут.\n", p.name, p.series, remaining);
            found++;
        }
    }
    if (found == 0) puts("Подходящих продуктов нет.");
    return 0;
}
