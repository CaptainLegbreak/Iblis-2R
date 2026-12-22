// Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::Clear, as protoc wrote it in network_d2rservices_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_login_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140719330
void Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<D2RServicesLoginAttempt*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 15) {
    ZR_(attempt_duration_ms_, error_);
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
