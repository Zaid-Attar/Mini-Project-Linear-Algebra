#include <cassert>
#include <iostream>
#include "storage/session_store.hpp"
#include "application/session_service.hpp"
#include "application/bank_service.hpp"
#include "application/protocol_service.hpp"
#include "lasc_adapter/lasc_service.hpp"

using namespace lasc::demo;

void run_session_tests() {
  auto store = std::make_shared<SessionStore>();
  auto session_service = std::make_shared<SessionService>(store);
  auto bank_service = std::make_shared<BankService>(store);
  auto lasc_service = std::make_shared<LascService>(97);
  auto protocol_service = std::make_shared<ProtocolService>(store, lasc_service);

  // 1. Create Session for 3 participants
  auto sess_created = session_service->createSession("Jury Verification Session", 3, "private_inner_product", 97);
  assert(sess_created.has_value());
  std::string session_id = sess_created->session_id;
  std::string join_code = sess_created->join_code;

  // 2. Reject join with wrong code
  auto bad_join = session_service->joinSession(session_id, "WRONGCODE", "Bank B");
  assert(!bad_join.has_value());

  // 3. Bank B joins with correct join code
  auto join_b = session_service->joinSession(session_id, join_code, "Bank B");
  assert(join_b.has_value());
  assert(join_b->participant_id == "B");

  // 4. Bank C joins with correct join code
  auto join_c = session_service->joinSession(session_id, join_code, "Bank C");
  assert(join_c.has_value());
  assert(join_c->participant_id == "C");

  // 5. Attempt 4th join should be rejected (participant limit is 3)
  auto join_d = session_service->joinSession(session_id, join_code, "Bank D");
  assert(!join_d.has_value());

  // 6. Bank A submits synthetic transaction
  RawTransaction tx;
  tx.transaction_id = "TX-JURY-01";
  tx.amount = 24000.0;
  tx.usual_amount = 2000.0;
  tx.transactions_last_hour = 8;
  tx.new_recipient = true;

  auto sub_a = bank_service->submitTransaction(session_id, "A", tx);
  assert(sub_a.accepted);
  assert(sub_a.features == std::vector<uint64_t>({10, 8, 1}));

  // 7. Bank B submits weights [2, 3, 5]
  auto sub_b = bank_service->submitPrivateVector(session_id, "B", {2, 3, 5});
  assert(sub_b.accepted);

  // 8. Run Computation
  auto comp_res = protocol_service->runComputation(session_id);
  assert(comp_res.success);
  assert(comp_res.result.has_value());
  assert(comp_res.result->secure_result == 49);
  assert(comp_res.result->verification.matches_plaintext);

  // 9. Close session and verify no more inputs accepted
  bool closed = session_service->closeSession(session_id);
  assert(closed);
  auto sub_after_close = bank_service->submitPrivateVector(session_id, "C", {1, 1, 1});
  assert(!sub_after_close.accepted);
}
