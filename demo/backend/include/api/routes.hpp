#ifndef LASC_DEMO_API_ROUTES_HPP_
#define LASC_DEMO_API_ROUTES_HPP_

#include <memory>
#include "../third_party/httplib.h"
#include "config/config.hpp"
#include "application/session_service.hpp"
#include "application/bank_service.hpp"
#include "application/protocol_service.hpp"
#include "upload/upload_service.hpp"
#include "storage/session_store.hpp"
#include "lasc_adapter/lasc_service.hpp"

namespace lasc::demo {

void register_routes(
    httplib::Server& svr,
    std::shared_ptr<SessionStore> store,
    std::shared_ptr<SessionService> session_service,
    std::shared_ptr<BankService> bank_service,
    std::shared_ptr<ProtocolService> protocol_service,
    std::shared_ptr<UploadService> upload_service,
    std::shared_ptr<LascService> lasc_service,
    const ServerConfig& config = ServerConfig{});

} // namespace lasc::demo

#endif // LASC_DEMO_API_ROUTES_HPP_
