#include <cassert>
#include <iostream>
#include <stdexcept>
#include "domain/transaction.hpp"
#include "application/analysis_service.hpp"

using namespace lasc::demo;

void run_feature_engineering_tests() {
  // Test 1: Standard specification transaction:
  // Amount: 24,000, Usual: 2,000, Frequency: 8, New recipient: true
  // Expected: [min(12, 10)=10, min(8, 10)=8, 1]
  {
    RawTransaction tx;
    tx.amount = 24000.0;
    tx.usual_amount = 2000.0;
    tx.transactions_last_hour = 8;
    tx.new_recipient = true;

    FeatureVector fv = engineer_features(tx);
    assert(fv.amount_anomaly == 10);
    assert(fv.frequency == 8);
    assert(fv.new_recipient == 1);
  }

  // Test 2: Frequency below bound and new recipient false
  {
    RawTransaction tx;
    tx.amount = 1500.0;
    tx.usual_amount = 1000.0;
    tx.transactions_last_hour = 2;
    tx.new_recipient = false;

    FeatureVector fv = engineer_features(tx);
    assert(fv.amount_anomaly == 1);
    assert(fv.frequency == 2);
    assert(fv.new_recipient == 0);
  }

  // Test 3: Frequency saturation at 10
  {
    RawTransaction tx;
    tx.amount = 100.0;
    tx.usual_amount = 100.0;
    tx.transactions_last_hour = 25;
    tx.new_recipient = true;

    FeatureVector fv = engineer_features(tx);
    assert(fv.amount_anomaly == 1);
    assert(fv.frequency == 10); // clamped to 10
    assert(fv.new_recipient == 1);
  }

  // Test 4: Rejection of zero usual_amount
  {
    RawTransaction tx;
    tx.amount = 100.0;
    tx.usual_amount = 0.0;
    tx.transactions_last_hour = 1;
    tx.new_recipient = false;

    bool threw = false;
    try {
      engineer_features(tx);
    } catch (const std::invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }

  // Test 5: Rejection of negative amount
  {
    RawTransaction tx;
    tx.amount = -500.0;
    tx.usual_amount = 1000.0;
    tx.transactions_last_hour = 1;
    tx.new_recipient = false;

    bool threw = false;
    try {
      engineer_features(tx);
    } catch (const std::invalid_argument&) {
      threw = true;
    }
    assert(threw);
  }
}
