// bgs::protocol::authentication::v2::client::LogonCompleteNotification::mutable_record, as protoc wrote it in authentication_listener.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#define IBLIS_KEPT_LogonCompleteNotification_record
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static LogonRecord* LogonRecord_default_instance_;   // 0x0000000141E10368
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::authentication::v2::client::LogonRecord::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  geoip_country_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  session_key_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  employee_only_mode_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v2::client::LogonRecord::LogonRecord()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v2.client.LogonRecord)
}

// 0x000000014128ABD0
::bgs::protocol::authentication::v2::client::LogonRecord* bgs::protocol::authentication::v2::client::LogonCompleteNotification::mutable_record() {
  set_has_record();
  if (record_ == NULL) record_ = new ::bgs::protocol::authentication::v2::client::LogonRecord;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.authentication.v2.client.LogonCompleteNotification.record)
  return record_;
}
