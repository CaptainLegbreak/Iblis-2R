// bgs::protocol::notification::v2::client::Filter::IsInitialized, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124D790
bool bgs::protocol::notification::v2::client::Filter::IsInitialized() const {

  if (has_handle()) {
    if (!this->handle().IsInitialized()) return false;
  }
  return true;
}
