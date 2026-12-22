// bgs::protocol::notification::v1::PublishRequest::IsInitialized, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141251E50
bool bgs::protocol::notification::v1::PublishRequest::IsInitialized() const {

  if (has_target()) {
    if (!this->target().IsInitialized()) return false;
  }
  if (has_notification()) {
    if (!this->notification().IsInitialized()) return false;
  }
  return true;
}
