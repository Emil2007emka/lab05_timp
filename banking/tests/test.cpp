#include <gtest/gtest.h>
#include "Account.h"
#include "Transaction.h"

// Тесты для Account
TEST(AccountTest, DepositIncreasesBalance) {
    Account acc(1, 0);
    acc.Lock();
    acc.ChangeBalance(100);
    acc.Unlock();
    EXPECT_EQ(acc.GetBalance(), 100);
}

TEST(AccountTest, WithdrawDecreasesBalance) {
    Account acc(1, 100);
    acc.Lock();
    acc.ChangeBalance(-50);
    acc.Unlock();
    EXPECT_EQ(acc.GetBalance(), 50);
}

TEST(AccountTest, ChangeBalanceWithoutLockThrows) {
    Account acc(1, 100);
    EXPECT_THROW(acc.ChangeBalance(50), std::runtime_error);
}

TEST(AccountTest, LockTwiceThrows) {
    Account acc(1, 100);
    acc.Lock();
    EXPECT_THROW(acc.Lock(), std::runtime_error);
}

// Тесты для Transaction
TEST(TransactionTest, TransferMovesMoney) {
    Account from(1, 200);
    Account to(2, 100);  // Даем начальный баланс to
    Transaction tx;
    tx.set_fee(1);
    
    bool result = tx.Make(from, to, 100);
    
    EXPECT_TRUE(result);
    EXPECT_EQ(from.GetBalance(), 200);   // from не меняется? 
    EXPECT_EQ(to.GetBalance(), 99);      // 100 + 100 - 101 = 99
}

TEST(TransactionTest, TransferLessThan100Throws) {
    Account from(1, 200);
    Account to(2, 0);
    Transaction tx;
    
    EXPECT_THROW(tx.Make(from, to, 50), std::logic_error);
}

TEST(TransactionTest, TransferWithHighFeeFails) {
    Account from(1, 200);
    Account to(2, 0);
    Transaction tx;
    tx.set_fee(60);
    
    bool result = tx.Make(from, to, 100);
    
    EXPECT_FALSE(result);
}

TEST(TransactionTest, TransferMoreThanBalanceFails) {
    Account from(1, 100);
    Account to(2, 0);
    Transaction tx;
    tx.set_fee(1);
    
    bool result = tx.Make(from, to, 150);
    
    EXPECT_FALSE(result);
    EXPECT_EQ(from.GetBalance(), 100);
    EXPECT_EQ(to.GetBalance(), 0);
}
