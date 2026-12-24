// bgs::protocol::session::v1::GetGameSessionInfoResponse::mutable_session_info, as protoc wrote it in session_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_GetGameSessionInfoResponse_session_info
#include "bgs/low/pb/client/session_service.pb.h"
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameSessionInfo* GameSessionInfo_default_instance_;   // 0x0000000141E10450
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::GameSessionInfo::SharedCtor() {
  _cached_size_ = 0;
  start_time_ = 0u;
  location_ = NULL;
  has_benefactor_ = false;
  is_using_igr_ = false;
  parental_controls_active_ = false;
  start_time_sec_ = GOOGLE_ULONGLONG(0);
  igr_id_ = NULL;
  platform_id_ = 0u;
  igr_paid_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::GameSessionInfo::GameSessionInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.GameSessionInfo)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::GameSessionInfo::SharedDtor() {
  if (this != GameSessionInfo_default_instance_) {
    delete location_;
    delete igr_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GameSessionInfo::~GameSessionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GameSessionInfo)
  SharedDtor();
}

// 0x00000001411B4D20
::bgs::protocol::session::v1::GameSessionInfo* bgs::protocol::session::v1::GetGameSessionInfoResponse::mutable_session_info() {
  set_has_session_info();
  if (session_info_ == NULL) session_info_ = new ::bgs::protocol::session::v1::GameSessionInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v1.GetGameSessionInfoResponse.session_info)
  return session_info_;
}
