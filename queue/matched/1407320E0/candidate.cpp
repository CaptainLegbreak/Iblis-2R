// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::New, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemChronicleAdded* ItemChronicleAdded_default_instance_;   // 0x0000000141DDCDC8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  user_data_ = NULL;
  entry_id_ = 0u;
  entry_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::ItemChronicleAdded()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
}

// 0x00000001407320E0
Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded* Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::New() const {
  return new ItemChronicleAdded;
}
