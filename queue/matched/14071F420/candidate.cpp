// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::New, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static D2RServiceDisconnect* D2RServiceDisconnect_default_instance_;   // 0x0000000141DDCD50
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  connection_duration_ms_ = GOOGLE_ULONGLONG(0);
  error_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::D2RServiceDisconnect()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SharedDtor() {
  if (this != D2RServiceDisconnect_default_instance_) {
    delete user_data_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::~D2RServiceDisconnect() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
  SharedDtor();
}

// 0x000000014071F420
Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect* Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::New() const {
  return new D2RServiceDisconnect;
}
