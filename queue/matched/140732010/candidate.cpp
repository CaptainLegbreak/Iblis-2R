// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::~ItemChronicleAdded, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SharedDtor() {
  if (entry_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete entry_type_;
  }
  if (this != default_instance_) {
    delete user_data_;
    delete game_context_;
  }
}

// 0x0000000140732010
IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::~ItemChronicleAdded() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
  SharedDtor();
}
