// Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_memory_details, as protoc wrote it in user_report_V4.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_UserReportV4_memory_details
#include "user_report_V4.pb.h"
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::MemoryDetails::SharedCtor() {
  _cached_size_ = 0;
  total_memory_gb_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::MemoryDetails::MemoryDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::MemoryDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::MemoryDetails::~MemoryDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.MemoryDetails)
  SharedDtor();
}

// 0x0000000140C82930
::Blizzard::Telemetry::Fenway::Client::MemoryDetails* Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_memory_details() {
  set_has_memory_details();
  if (memory_details_ == NULL) memory_details_ = new ::Blizzard::Telemetry::Fenway::Client::MemoryDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.UserReportV4.memory_details)
  return memory_details_;
}
