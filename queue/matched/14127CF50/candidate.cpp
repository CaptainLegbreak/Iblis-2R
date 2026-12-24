// bgs::protocol::session::v2::client::CreateOptions::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static CreateOptions* CreateOptions_default_instance_;   // 0x0000000141E102E8
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v2::client::CreateOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  mac_address_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::CreateOptions::CreateOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.CreateOptions)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::CreateOptions::SharedDtor() {
  if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mac_address_;
  }
  if (this != CreateOptions_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::CreateOptions::~CreateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.CreateOptions)
  SharedDtor();
}

// 0x000000014127CF50
bgs::protocol::session::v2::client::CreateOptions* bgs::protocol::session::v2::client::CreateOptions::New() const {
  return new CreateOptions;
}
