#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// 1. Оголошуємо структуру та функцію (можна прямо тут або через header)
struct AnalysisResult {
    int totalLines;
    int emptyLines;
    size_t maxLength;
    string targetLine;
};

AnalysisResult analyzeData(const vector<string>& data, char start, char end) {
    AnalysisResult res = { 0, 0, 0, "No matching line found" };
    bool foundTarget = false;

    res.totalLines = (int)data.size();
    for (const string& line : data) {
        if (line.empty()) {
            res.emptyLines++;
        }
        if (line.length() > res.maxLength) {
            res.maxLength = line.length();
        }
        if (!foundTarget && !line.empty() && line.front() == start && line.back() == end) {
            res.targetLine = line;
            foundTarget = true;
        }
    }
    return res;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestMethod1)
        {
            // ПІДГОТОВКА (Arrange)
            vector<string> testData = { "Apple", "", "Banana", "Area" };
            char start = 'A';
            char end = 'a';

            // ДІЯ (Act)
            AnalysisResult result = analyzeData(testData, start, end);

            // ПЕРЕВІРКА (Assert) - використовуємо методи Visual Studio
            Assert::AreEqual(4, result.totalLines);
            Assert::AreEqual(1, result.emptyLines);
            Assert::AreEqual(string("Area"), result.targetLine);
        }
    };
}