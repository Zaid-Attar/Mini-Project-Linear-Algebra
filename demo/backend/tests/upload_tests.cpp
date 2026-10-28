#include <cassert>
#include <iostream>
#include "upload/csv_parser.hpp"
#include "upload/json_parser.hpp"

using namespace lasc::demo;

void run_upload_tests() {
  // Test 1: Valid CSV
  {
    std::string csv = 
      "transaction_id,amount,usual_amount,transactions_last_hour,new_recipient\n"
      "TX-1001,24000,2000,8,true\n"
      "TX-1002,1500,1000,2,false\n"
      "TX-1003,50000,5000,7,true\n";

    std::vector<RawTransaction> accepted;
    ValidationReport rep = CsvParser::parse(csv, accepted);

    assert(rep.records_received == 3);
    assert(rep.records_accepted == 3);
    assert(rep.records_rejected == 0);
    assert(accepted.size() == 3);
    assert(accepted[0].transaction_id == "TX-1001");
    assert(accepted[0].amount == 24000.0);
    assert(accepted[1].new_recipient == false);
  }

  // Test 2: CSV with invalid row (usual_amount == 0)
  {
    std::string csv = 
      "transaction_id,amount,usual_amount,transactions_last_hour,new_recipient\n"
      "TX-2001,1000,500,1,false\n"
      "TX-2002,2000,0,2,true\n";

    std::vector<RawTransaction> accepted;
    ValidationReport rep = CsvParser::parse(csv, accepted);

    assert(rep.records_received == 2);
    assert(rep.records_accepted == 1);
    assert(rep.records_rejected == 1);
    assert(!rep.errors.empty());
    assert(rep.errors[0].field == "usual_amount");
  }

  // Test 3: Valid JSON array
  {
    std::string json_str = R"([
      {"transaction_id": "TX-J1", "amount": 24000, "usual_amount": 2000, "transactions_last_hour": 8, "new_recipient": true},
      {"transaction_id": "TX-J2", "amount": 1000, "usual_amount": 1000, "transactions_last_hour": 1, "new_recipient": false}
    ])";

    std::vector<RawTransaction> accepted;
    ValidationReport rep = JsonParser::parse(json_str, accepted);

    assert(rep.records_received == 2);
    assert(rep.records_accepted == 2);
    assert(rep.records_rejected == 0);
    assert(accepted[0].amount == 24000);
  }

  // Test 4: Malformed JSON
  {
    std::string json_bad = "{ not a valid json ";
    std::vector<RawTransaction> accepted;
    ValidationReport rep = JsonParser::parse(json_bad, accepted);

    assert(rep.status == "rejected");
    assert(!rep.errors.empty());
  }
}
