// bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::Clear, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// authentication_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::authentication::v2::client::LogonQueueState::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<LogonQueueState*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  ZR_(estimated_queue_exit_time_s_, position_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014128BF60
void bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::Clear() {
  if (has_state()) {
    if (state_ != NULL) state_->::bgs::protocol::authentication::v2::client::LogonQueueState::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
