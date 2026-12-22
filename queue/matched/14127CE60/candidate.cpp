// bgs::protocol::session::v2::client::CreateOptions::~CreateOptions, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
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

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v2::client::CreateOptions::CreateOptions() {}

// 0x000000014127CE60 thunk vdtor:bgs::protocol::session::v2::client::CreateOptions
