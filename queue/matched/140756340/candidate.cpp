// Blizzard::Telemetry::Fenway::Client::GpuDetails::~GpuDetails, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GpuDetails* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GpuDetails::SharedDtor() {
  if (device_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete device_name_;
  }
  if (this != GpuDetails_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GpuDetails::~GpuDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GpuDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::GpuDetails::GpuDetails() {}

// 0x0000000140756340 thunk vdtor:Blizzard::Telemetry::Fenway::Client::GpuDetails
