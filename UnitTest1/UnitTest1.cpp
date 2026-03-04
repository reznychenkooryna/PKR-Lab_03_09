#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.9/ПКР РІ-13 Резниченко ЛР-3.9.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		TEST_METHOD(TestInsertBST)
		{
			Node* root = nullptr;
			insertBST(root, 50);
			insertBST(root, 30);
			insertBST(root, 70);

			Assert::IsNotNull(root);
			Assert::AreEqual(50, root->data);
			Assert::AreEqual(30, root->left->data);
			Assert::AreEqual(70, root->right->data);

			deleteBranch(root);
		}
	};
}
