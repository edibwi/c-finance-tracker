

// <test_code>
#include "unity.h"
#include "finance_tracker.h"

void setUp(void) {
}

void tearDown(void) {
}

/* ===== Tests for is_valid_date ===== */

void test_is_valid_date_ValidRegularDate(void) {
    Date d = {2023, 6, 15};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_ValidJan31(void) {
    Date d = {2023, 1, 31};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_ValidFeb28NonLeap(void) {
    Date d = {2023, 2, 28};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_InvalidFeb29NonLeap(void) {
    Date d = {2023, 2, 29};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_ValidFeb29LeapYear(void) {
    Date d = {2024, 2, 29};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_ValidFeb29CenturyLeapYear(void) {
    Date d = {2000, 2, 29};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_InvalidFeb29CenturyNonLeap(void) {
    Date d = {1900, 2, 29};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_ValidFeb28CenturyNonLeap(void) {
    Date d = {1900, 2, 28};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_InvalidMonth0(void) {
    Date d = {2023, 0, 15};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_InvalidMonth13(void) {
    Date d = {2023, 13, 15};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_InvalidDay0(void) {
    Date d = {2023, 6, 0};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_InvalidDay32(void) {
    Date d = {2023, 1, 32};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_InvalidYearTooLow(void) {
    Date d = {1899, 6, 15};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_InvalidYearTooHigh(void) {
    Date d = {2101, 6, 15};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_BoundaryYear1900(void) {
    Date d = {1900, 1, 1};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_BoundaryYear2100(void) {
    Date d = {2100, 12, 31};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_April30Valid(void) {
    Date d = {2023, 4, 30};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_April31Invalid(void) {
    Date d = {2023, 4, 31};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_June30Valid(void) {
    Date d = {2023, 6, 30};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_June31Invalid(void) {
    Date d = {2023, 6, 31};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_September30Valid(void) {
    Date d = {2023, 9, 30};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_September31Invalid(void) {
    Date d = {2023, 9, 31};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_November30Valid(void) {
    Date d = {2023, 11, 30};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_November31Invalid(void) {
    Date d = {2023, 11, 31};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_December31Valid(void) {
    Date d = {2023, 12, 31};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

void test_is_valid_date_LeapYearDivisibleBy400(void) {
    Date d = {2400, 2, 29};
    /* 2400 > 2100, so year check fails first */
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_LeapYear1600(void) {
    /* 1600 < 1900, so year check fails */
    Date d = {1600, 2, 29};
    TEST_ASSERT_FALSE(is_valid_date(d));
}

void test_is_valid_date_LeapYear2096(void) {
    Date d = {2096, 2, 29};
    TEST_ASSERT_TRUE(is_valid_date(d));
}

/* ===== Tests for date_to_string ===== */

void test_date_to_string_RegularDate(void) {
    Date d = {2023, 6, 15};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(d, buffer);
    TEST_ASSERT_EQUAL_STRING("2023-06-15", buffer);
}

void test_date_to_string_SingleDigitMonthDay(void) {
    Date d = {2023, 1, 5};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(d, buffer);
    TEST_ASSERT_EQUAL_STRING("2023-01-05", buffer);
}

void test_date_to_string_December31(void) {
    Date d = {2023, 12, 31};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(d, buffer);
    TEST_ASSERT_EQUAL_STRING("2023-12-31", buffer);
}

void test_date_to_string_Year1900(void) {
    Date d = {1900, 1, 1};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(d, buffer);
    TEST_ASSERT_EQUAL_STRING("1900-01-01", buffer);
}

void test_date_to_string_ZeroPaddedYear(void) {
    /* Year with leading zeros in 4-digit format */
    Date d = {2000, 10, 10};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(d, buffer);
    TEST_ASSERT_EQUAL_STRING("2000-10-10", buffer);
}

/* ===== Tests for string_to_date ===== */

void test_string_to_date_ValidString(void) {
    Date d = string_to_date("2023-06-15");
    TEST_ASSERT_EQUAL_INT(2023, d.year);
    TEST_ASSERT_EQUAL_INT(6, d.month);
    TEST_ASSERT_EQUAL_INT(15, d.day);
}

void test_string_to_date_January1(void) {
    Date d = string_to_date("2000-01-01");
    TEST_ASSERT_EQUAL_INT(2000, d.year);
    TEST_ASSERT_EQUAL_INT(1, d.month);
    TEST_ASSERT_EQUAL_INT(1, d.day);
}

void test_string_to_date_December31(void) {
    Date d = string_to_date("2099-12-31");
    TEST_ASSERT_EQUAL_INT(2099, d.year);
    TEST_ASSERT_EQUAL_INT(12, d.month);
    TEST_ASSERT_EQUAL_INT(31, d.day);
}

void test_string_to_date_Roundtrip(void) {
    Date original = {2023, 7, 4};
    char buffer[DATE_FORMAT_LENGTH];
    date_to_string(original, buffer);
    Date result = string_to_date(buffer);
    TEST_ASSERT_EQUAL_INT(original.year, result.year);
    TEST_ASSERT_EQUAL_INT(original.month, result.month);
    TEST_ASSERT_EQUAL_INT(original.day, result.day);
}

/* ===== Tests for trim_whitespace ===== */

void test_trim_whitespace_LeadingSpaces(void) {
    char str[] = "   hello";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

void test_trim_whitespace_TrailingSpaces(void) {
    char str[] = "hello   ";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

void test_trim_whitespace_BothSides(void) {
    char str[] = "   hello   ";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

void test_trim_whitespace_NoWhitespace(void) {
    char str[] = "hello";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

void test_trim_whitespace_OnlySpaces(void) {
    char str[] = "     ";
    trim_whitespace(str);
    /* After trimming all spaces, result should be a single char or empty.
       The logic: start points past all spaces, end = start + 0 - 1 = start - 1.
       Since end > start is false, len = end - start + 1 = 0. So str[0] = '\0'. 
       Actually: start points to '\0', strlen(start) = 0, end = start - 1.
       end > start is false, so len = end - start + 1 = 0. str[0] = '\0'. */
    TEST_ASSERT_EQUAL_STRING("", str);
}

void test_trim_whitespace_Tabs(void) {
    char str[] = "\t\thello\t\t";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

void test_trim_whitespace_MixedWhitespace(void) {
    char str[] = " \t hello world \t ";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello world", str);
}

void test_trim_whitespace_NullPointer(void) {
    /* Should not crash */
    trim_whitespace(NULL);
}

void test_trim_whitespace_SingleChar(void) {
    char str[] = "a";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("a", str);
}

void test_trim_whitespace_SingleSpace(void) {
    char str[] = " ";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("", str);
}

void test_trim_whitespace_NewlineChars(void) {
    char str[] = "\n\nhello\n\n";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello", str);
}

/* ===== Tests for compare_dates ===== */

void test_compare_dates_Equal(void) {
    Date d1 = {2023, 6, 15};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_EQUAL_INT(0, compare_dates(d1, d2));
}

void test_compare_dates_FirstYearEarlier(void) {
    Date d1 = {2022, 6, 15};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) < 0);
}

void test_compare_dates_FirstYearLater(void) {
    Date d1 = {2024, 6, 15};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) > 0);
}

void test_compare_dates_FirstMonthEarlier(void) {
    Date d1 = {2023, 5, 15};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) < 0);
}

void test_compare_dates_FirstMonthLater(void) {
    Date d1 = {2023, 7, 15};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) > 0);
}

void test_compare_dates_FirstDayEarlier(void) {
    Date d1 = {2023, 6, 14};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) < 0);
}

void test_compare_dates_FirstDayLater(void) {
    Date d1 = {2023, 6, 16};
    Date d2 = {2023, 6, 15};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) > 0);
}

void test_compare_dates_YearDominatesMonth(void) {
    Date d1 = {2024, 1, 1};
    Date d2 = {2023, 12, 31};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) > 0);
}

void test_compare_dates_MonthDominatesDay(void) {
    Date d1 = {2023, 7, 1};
    Date d2 = {2023, 6, 30};
    TEST_ASSERT_TRUE(compare_dates(d1, d2) > 0);
}

/* ===== Tests for format_currency ===== */

void test_format_currency_PositiveAmount(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(123.45, buffer);
    TEST_ASSERT_EQUAL_STRING("$123.45", buffer);
}

void test_format_currency_Zero(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(0.0, buffer);
    TEST_ASSERT_EQUAL_STRING("$0.00", buffer);
}

void test_format_currency_NegativeAmount(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(-50.00, buffer);
    TEST_ASSERT_EQUAL_STRING("$-50.00", buffer);
}

void test_format_currency_LargeAmount(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(999999.99, buffer);
    TEST_ASSERT_EQUAL_STRING("$999999.99", buffer);
}

void test_format_currency_SmallAmount(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(0.01, buffer);
    TEST_ASSERT_EQUAL_STRING("$0.01", buffer);
}

void test_format_currency_RoundsToTwoDecimals(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(10.999, buffer);
    TEST_ASSERT_EQUAL_STRING("$11.00", buffer);
}

void test_format_currency_WholeNumber(void) {
    char buffer[MAX_STRING_LENGTH];
    format_currency(100.0, buffer);
    TEST_ASSERT_EQUAL_STRING("$100.00", buffer);
}

/* ===== Tests for validate_amount ===== */

void test_validate_amount_ValidPositive(void) {
    TEST_ASSERT_TRUE(validate_amount(100.0));
}

void test_validate_amount_ValidSmall(void) {
    TEST_ASSERT_TRUE(validate_amount(0.01));
}

void test_validate_amount_ValidLarge(void) {
    TEST_ASSERT_TRUE(validate_amount(999999.0));
}

void test_validate_amount_Zero(void) {
    TEST_ASSERT_FALSE(validate_amount(0.0));
}

void test_validate_amount_Negative(void) {
    TEST_ASSERT_FALSE(validate_amount(-1.0));
}

void test_validate_amount_AtUpperBound(void) {
    TEST_ASSERT_FALSE(validate_amount(1000000.0));
}

void test_validate_amount_AboveUpperBound(void) {
    TEST_ASSERT_FALSE(validate_amount(1000001.0));
}

void test_validate_amount_JustBelowUpperBound(void) {
    TEST_ASSERT_TRUE(validate_amount(999999.99));
}

void test_validate_amount_VerySmallPositive(void) {
    TEST_ASSERT_TRUE(validate_amount(0.001));
}

/* ===== Tests for validate_date_string ===== */

void test_validate_date_string_Valid(void) {
    TEST_ASSERT_TRUE(validate_date_string("2023-06-15"));
}

void test_validate_date_string_ValidBoundary(void) {
    TEST_ASSERT_TRUE(validate_date_string("0000-00-00"));
}

void test_validate_date_string_TooShort(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023-6-15"));
}

void test_validate_date_string_TooLong(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023-06-150"));
}

void test_validate_date_string_WrongSeparator(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023/06/15"));
}

void test_validate_date_string_MissingSeparator(void) {
    TEST_ASSERT_FALSE(validate_date_string("20230615xx"));
}

void test_validate_date_string_LettersInYear(void) {
    TEST_ASSERT_FALSE(validate_date_string("20a3-06-15"));
}

void test_validate_date_string_LettersInMonth(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023-0a-15"));
}

void test_validate_date_string_LettersInDay(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023-06-1a"));
}

void test_validate_date_string_Empty(void) {
    TEST_ASSERT_FALSE(validate_date_string(""));
}

void test_validate_date_string_OnlyDashes(void) {
    TEST_ASSERT_FALSE(validate_date_string("----"));
}

void test_validate_date_string_SpacesInstead(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023 06 15"));
}

void test_validate_date_string_FirstDashWrong(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023X06-15"));
}

void test_validate_date_string_SecondDashWrong(void) {
    TEST_ASSERT_FALSE(validate_date_string("2023-06X15"));
}

/* ===== Tests for validate_category_name ===== */

void test_validate_category_name_Valid(void) {
    TEST_ASSERT_TRUE(validate_category_name("Food"));
}

void test_validate_category_name_ValidWithSpaces(void) {
    TEST_ASSERT_TRUE(validate_category_name("Dining Out"));
}

void test_validate_category_name_ValidWithHyphen(void) {
    TEST_ASSERT_TRUE(validate_category_name("Day-to-day"));
}

void test_validate_category_name_ValidWithUnderscore(void) {
    TEST_ASSERT_TRUE(validate_category_name("my_category"));
}

void test_validate_category_name_ValidWithNumbers(void) {
    TEST_ASSERT_TRUE(validate_category_name("Category1"));
}

void test_validate_category_name_Empty(void) {
    TEST_ASSERT_FALSE(validate_category_name(""));
}

void test_validate_category_name_TooLong(void) {
    /* MAX_CATEGORY_NAME is 50, so a string of length 50 should fail (>= MAX_CATEGORY_NAME) */
    char long_name[51];
    memset(long_name, 'a', 50);
    long_name[50] = '\0';
    TEST_ASSERT_FALSE(validate_category_name(long_name));
}

void test_validate_category_name_ExactlyMaxMinus1(void) {
    /* Length 49 should be valid */
    char name[50];
    memset(name, 'a', 49);
    name[49] = '\0';
    TEST_ASSERT_TRUE(validate_category_name(name));
}

void test_validate_category_name_SpecialChars(void) {
    TEST_ASSERT_FALSE(validate_category_name("Food!"));
}

void test_validate_category_name_AtSign(void) {
    TEST_ASSERT_FALSE(validate_category_name("cat@gory"));
}

void test_validate_category_name_Slash(void) {
    TEST_ASSERT_FALSE(validate_category_name("Food/Drink"));
}

void test_validate_category_name_SingleChar(void) {
    TEST_ASSERT_TRUE(validate_category_name("A"));
}

void test_validate_category_name_SingleDigit(void) {
    TEST_ASSERT_TRUE(validate_category_name("1"));
}

void test_validate_category_name_DotInvalid(void) {
    TEST_ASSERT_FALSE(validate_category_name("misc."));
}

void test_validate_category_name_ParenthesisInvalid(void) {
    TEST_ASSERT_FALSE(validate_category_name("Food(s)"));
}

/* ===== Additional edge case tests ===== */

void test_is_valid_date_AllMonths31Days(void) {
    /* Months with 31 days: 1, 3, 5, 7, 8, 10, 12 */
    int months_31[] = {1, 3, 5, 7, 8, 10, 12};
    for (int i = 0; i < 7; i++) {
        Date d = {2023, months_31[i], 31};
        TEST_ASSERT_TRUE(is_valid_date(d));
    }
}

void test_is_valid_date_AllMonths30Days(void) {
    /* Months with 30 days: 4, 6, 9, 11 */
    int months_30[] = {4, 6, 9, 11};
    for (int i = 0; i < 4; i++) {
        Date d = {2023, months_30[i], 30};
        TEST_ASSERT_TRUE(is_valid_date(d));
    }
}

void test_compare_dates_SameYearSameMonthSameDay(void) {
    Date d1 = {2000, 1, 1};
    Date d2 = {2000, 1, 1};
    TEST_ASSERT_EQUAL_INT(0, compare_dates(d1, d2));
}

void test_string_to_date_ZeroPadded(void) {
    Date d = string_to_date("2023-01-09");
    TEST_ASSERT_EQUAL_INT(2023, d.year);
    TEST_ASSERT_EQUAL_INT(1, d.month);
    TEST_ASSERT_EQUAL_INT(9, d.day);
}

void test_trim_whitespace_InternalSpacesPreserved(void) {
    char str[] = "  hello   world  ";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("hello   world", str);
}

void test_trim_whitespace_EmptyString(void) {
    char str[] = "";
    trim_whitespace(str);
    TEST_ASSERT_EQUAL_STRING("", str);
}

int main(void) {
    UNITY_BEGIN();

    /* is_valid_date tests */
    RUN_TEST(test_is_valid_date_ValidRegularDate);
    RUN_TEST(test_is_valid_date_ValidJan31);
    RUN_TEST(test_is_valid_date_ValidFeb28NonLeap);
    RUN_TEST(test_is_valid_date_InvalidFeb29NonLeap);
    RUN_TEST(test_is_valid_date_ValidFeb29LeapYear);
    RUN_TEST(test_is_valid_date_ValidFeb29CenturyLeapYear);
    RUN_TEST(test_is_valid_date_InvalidFeb29CenturyNonLeap);
    RUN_TEST(test_is_valid_date_ValidFeb28CenturyNonLeap);
    RUN_TEST(test_is_valid_date_InvalidMonth0);
    RUN_TEST(test_is_valid_date_InvalidMonth13);
    RUN_TEST(test_is_valid_date_InvalidDay0);
    RUN_TEST(test_is_valid_date_InvalidDay32);
    RUN_TEST(test_is_valid_date_InvalidYearTooLow);
    RUN_TEST(test_is_valid_date_InvalidYearTooHigh);
    RUN_TEST(test_is_valid_date_BoundaryYear1900);
    RUN_TEST(test_is_valid_date_BoundaryYear2100);
    RUN_TEST(test_is_valid_date_April30Valid);
    RUN_TEST(test_is_valid_date_April31Invalid);
    RUN_TEST(test_is_valid_date_June30Valid);
    RUN_TEST(test_is_valid_date_June31Invalid);
    RUN_TEST(test_is_valid_date_September30Valid);
    RUN_TEST(test_is_valid_date_September31Invalid);
    RUN_TEST(test_is_valid_date_November30Valid);
    RUN_TEST(test_is_valid_date_November31Invalid);
    RUN_TEST(test_is_valid_date_December31Valid);
    RUN_TEST(test_is_valid_date_LeapYearDivisibleBy400);
    RUN_TEST(test_is_valid_date_LeapYear1600);
    RUN_TEST(test_is_valid_date_LeapYear2096);
    RUN_TEST(test_is_valid_date_AllMonths31Days);
    RUN_TEST(test_is_valid_date_AllMonths30Days);

    /* date_to_string tests */
    RUN_TEST(test_date_to_string_RegularDate);
    RUN_TEST(test_date_to_string_SingleDigitMonthDay);
    RUN_TEST(test_date_to_string_December31);
    RUN_TEST(test_date_to_string_Year1900);
    RUN_TEST(test_date_to_string_ZeroPaddedYear);

    /* string_to_date tests */
    RUN_TEST(test_string_to_date_ValidString);
    RUN_TEST(test_string_to_date_January1);
    RUN_TEST(test_string_to_date_December31);
    RUN_TEST(test_string_to_date_Roundtrip);
    RUN_TEST(test_string_to_date_ZeroPadded);

    /* trim_whitespace tests */
    RUN_TEST(test_trim_whitespace_LeadingSpaces);
    RUN_TEST(test_trim_whitespace_TrailingSpaces);
    RUN_TEST(test_trim_whitespace_BothSides);
    RUN_TEST(test_trim_whitespace_NoWhitespace);
    RUN_TEST(test_trim_whitespace_OnlySpaces);
    RUN_TEST(test_trim_whitespace_Tabs);
    RUN_TEST(test_trim_whitespace_MixedWhitespace);
    RUN_TEST(test_trim_whitespace_NullPointer);
    RUN_TEST(test_trim_whitespace_SingleChar);
    RUN_TEST(test_trim_whitespace_SingleSpace);
    RUN_TEST(test_trim_whitespace_NewlineChars);
    RUN_TEST(test_trim_whitespace_InternalSpacesPreserved);
    RUN_TEST(test_trim_whitespace_EmptyString);

    /* compare_dates tests */
    RUN_TEST(test_compare_dates_Equal);
    RUN_TEST(test_compare_dates_FirstYearEarlier);
    RUN_TEST(test_compare_dates_FirstYearLater);
    RUN_TEST(test_compare_dates_FirstMonthEarlier);
    RUN_TEST(test_compare_dates_FirstMonthLater);
    RUN_TEST(test_compare_dates_FirstDayEarlier);
    RUN_TEST(test_compare_dates_FirstDayLater);
    RUN_TEST(test_compare_dates_YearDominatesMonth);
    RUN_TEST(test_compare_dates_MonthDominatesDay);
    RUN_TEST(test_compare_dates_SameYearSameMonthSameDay);

    /* format_currency tests */
    RUN_TEST(test_format_currency_PositiveAmount);
    RUN_TEST(test_format_currency_Zero);
    RUN_TEST(test_format_currency_NegativeAmount);
    RUN_TEST(test_format_currency_LargeAmount);
    RUN_TEST(test_format_currency_SmallAmount);
    RUN_TEST(test_format_currency_RoundsToTwoDecimals);
    RUN_TEST(test_format_currency_WholeNumber);

    /* validate_amount tests */
    RUN_TEST(test_validate_amount_ValidPositive);
    RUN_TEST(test_validate_amount_ValidSmall);
    RUN_TEST(test_validate_amount_ValidLarge);
    RUN_TEST(test_validate_amount_Zero);
    RUN_TEST(test_validate_amount_Negative);
    RUN_TEST(test_validate_amount_AtUpperBound);
    RUN_TEST(test_validate_amount_AboveUpperBound);
    RUN_TEST(test_validate_amount_JustBelowUpperBound);
    RUN_TEST(test_validate_amount_VerySmallPositive);

    /* validate_date_string tests */
    RUN_TEST(test_validate_date_string_Valid);
    RUN_TEST(test_validate_date_string_ValidBoundary);
    RUN_TEST(test_validate_date_string_TooShort);
    RUN_TEST(test_validate_date_string_TooLong);
    RUN_TEST(test_validate_date_string_WrongSeparator);
    RUN_TEST(test_validate_date_string_MissingSeparator);
    RUN_TEST(test_validate_date_string_LettersInYear);
    RUN_TEST(test_validate_date_string_LettersInMonth);
    RUN_TEST(test_validate_date_string_LettersInDay);
    RUN_TEST(test_validate_date_string_Empty);
    RUN_TEST(test_validate_date_string_OnlyDashes);
    RUN_TEST(test_validate_date_string_SpacesInstead);
    RUN_TEST(test_validate_date_string_FirstDashWrong);
    RUN_TEST(test_validate_date_string_SecondDashWrong);

    /* validate_category_name tests */
    RUN_TEST(test_validate_category_name_Valid);
    RUN_TEST(test_validate_category_name_ValidWithSpaces);
    RUN_TEST(test_validate_category_name_ValidWithHyphen);
    RUN_TEST(test_validate_category_name_ValidWithUnderscore);
    RUN_TEST(test_validate_category_name_ValidWithNumbers);
    RUN_TEST(test_validate_category_name_Empty);
    RUN_TEST(test_validate_category_name_TooLong);
    RUN_TEST(test_validate_category_name_ExactlyMaxMinus1);
    RUN_TEST(test_validate_category_name_SpecialChars);
    RUN_TEST(test_validate_category_name_AtSign);
    RUN_TEST(test_validate_category_name_Slash);
    RUN_TEST(test_validate_category_name_SingleChar);
    RUN_TEST(test_validate_category_name_SingleDigit);
    RUN_TEST(test_validate_category_name_DotInvalid);
    RUN_TEST(test_validate_category_name_ParenthesisInvalid);

    return UNITY_END();
}
// </test_code>