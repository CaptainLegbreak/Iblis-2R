// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::MergePartialFromCodedStream, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "client_loading_screen_updated.ltcg.h"

// 0x000000014072BF80
bool Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_game_context()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_cpu_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 2;
      case 2: {
        if (tag == 18) {
         parse_cpu_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_cpu_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_gpu_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 3;
      case 3: {
        if (tag == 26) {
         parse_gpu_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_gpu_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_memory_details;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 4;
      case 4: {
        if (tag == 34) {
         parse_memory_details:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_memory_details()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_loading_screen_duration_ms;
        break;
      }

      // optional uint64 loading_screen_duration_ms = 5;
      case 5: {
        if (tag == 40) {
         parse_loading_screen_duration_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &loading_screen_duration_ms_)));
          set_has_loading_screen_duration_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  return false;
#undef DO_
}
