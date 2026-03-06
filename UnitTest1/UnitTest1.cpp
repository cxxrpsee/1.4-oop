#include "pch.h"
#include "CppUnitTest.h"
#include "../1.4.oop/array.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestStringArray
{
    TEST_CLASS(UnitTestStringArray)
    {
    public:

        TEST_METHOD(SetAtTest)
        {
            StringArray arr(5);

            bool result = arr.setAt(0, "Hello");

            Assert::IsTrue(result);
            Assert::AreEqual((size_t)1, arr.getSize());
            Assert::AreEqual(string("Hello"), arr.getAt(0));
        }

        TEST_METHOD(SetAtOutOfRange)
        {
            StringArray arr(2);

            bool result = arr.setAt(5, "Test");

            Assert::IsFalse(result);
        }

        TEST_METHOD(ToStringTest)
        {
            StringArray arr(3);

            arr.setAt(0, "A");
            arr.setAt(1, "B");

            string expected = "{ A, B }";

            Assert::AreEqual(expected, arr.toString());
        }

        TEST_METHOD(ElementWiseConcatTest)
        {
            StringArray arr1(3);
            StringArray arr2(3);

            arr1.setAt(0, "A");
            arr1.setAt(1, "B");

            arr2.setAt(0, "1");
            arr2.setAt(1, "2");

            StringArray result = arr1.elementWiseConcat(arr2);

            Assert::AreEqual(string("A1"), result.getAt(0));
            Assert::AreEqual(string("B2"), result.getAt(1));
        }
    };
}