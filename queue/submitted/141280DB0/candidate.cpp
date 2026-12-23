// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
struct Owner_141280C90 { void Reset(); };   // 0x0000000141280C90

struct Message_141280DB0
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    union { ::google::protobuf::string* field1_; ::google::protobuf::uint32 field2_; } type_;// 0x18
    ::google::protobuf::uint32 _oneof_case_[1];             // 0x20
    enum TypeCase { kTypeNotSet = 0, kField1 = 1, kField2 = 2 };
    inline TypeCase type_case() const { return TypeCase(_oneof_case_[0]); }
    // the message's own clear of the oneof, inlined where a string takes over
    __forceinline void clear_type_inline() {
      switch (type_case()) {
        case kField1: {
          if (void* pMemory = type_.field1_) {
            type_.field1_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        default: break;
      }
      _oneof_case_[0] = kTypeNotSet;
    }
    inline void clear_type() { reinterpret_cast<Owner_141280C90*>(this)->Reset(); }

    inline const ::google::protobuf::string& field1() const { return type_case() == kField1 ? *type_.field1_ : ::google::protobuf::internal::GetEmptyStringAlreadyInited(); }
    inline ::google::protobuf::string* mutable_field1() {
      if (type_case() != kField1) {
        clear_type_inline();
        _oneof_case_[0] = kField1;
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field1_;
    }
};

// 0x0000000141280DB0
bool sub_0000000141280DB0(Message_141280DB0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field1()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field1(), ::google::protobuf::internal::WireFormat::PARSE, "field1"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint32 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          pThis->clear_type();
          DO_(sub_0000000140711F50(input, &pThis->type_.field2_));
          pThis->_oneof_case_[0] = Message_141280DB0::kField2;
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
              input, tag, &pThis->_unknown_fields_));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
