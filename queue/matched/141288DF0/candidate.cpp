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

struct Message_141288DF0
{
    const void* pVtbl;                                      // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];               // 0x10
    char unk0x14[0x4];
    ::google::protobuf::string* field1_;                    // 0x18
    ::google::protobuf::string* field2_;                    // 0x20
    ::google::protobuf::string* field3_;                    // 0x28
    ::google::protobuf::string* field12_;                   // 0x30
    union { ::google::protobuf::string* field10_; ::google::protobuf::string* field11_; } type_;// 0x38
    ::google::protobuf::uint32 _oneof_case_[1];             // 0x40

    inline ::google::protobuf::string* mutable_field1() {
      _has_bits_[0] |= 0x00000001u;
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }

    inline ::google::protobuf::string* mutable_field2() {
      _has_bits_[0] |= 0x00000002u;
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }

    inline ::google::protobuf::string* mutable_field3() {
      _has_bits_[0] |= 0x00000004u;
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }

    inline ::google::protobuf::string* mutable_field12() {
      _has_bits_[0] |= 0x00000020u;
      if (field12_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field12_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field12_;
    }
    enum TypeCase { kTypeNotSet = 0, kField10 = 10, kField11 = 11 };
    inline TypeCase type_case() const { return TypeCase(_oneof_case_[0]); }
    // the message's own clear of the oneof, inlined here
    __forceinline void clear_type() {
      switch (type_case()) {
        case kField10: {
          if (void* pMemory = type_.field10_) {
            type_.field10_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        case kField11: {
          if (void* pMemory = type_.field11_) {
            type_.field11_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        default: break;
      }
      _oneof_case_[0] = kTypeNotSet;
    }

    inline const ::google::protobuf::string& field10() const { return type_case() == kField10 ? *type_.field10_ : ::google::protobuf::internal::GetEmptyStringAlreadyInited(); }
    inline ::google::protobuf::string* mutable_field10() {
      if (type_case() != kField10) {
        clear_type();
        _oneof_case_[0] = kField10;
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field10_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field10_;
    }

    inline const ::google::protobuf::string& field11() const { return type_case() == kField11 ? *type_.field11_ : ::google::protobuf::internal::GetEmptyStringAlreadyInited(); }
    inline ::google::protobuf::string* mutable_field11() {
      if (type_case() != kField11) {
        clear_type();
        _oneof_case_[0] = kField11;
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field11_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field11_;
    }
};

// 0x0000000141288DF0
bool sub_0000000141288DF0(Message_141288DF0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bytes field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field2_, ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional string field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field3()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field3_, ::google::protobuf::internal::WireFormat::PARSE, "field3"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional string field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field10(), ::google::protobuf::internal::WireFormat::PARSE, "field10"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional string field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field11()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field11(), ::google::protobuf::internal::WireFormat::PARSE, "field11"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional string field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field12()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            *pThis->field12_, ::google::protobuf::internal::WireFormat::PARSE, "field12"));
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
