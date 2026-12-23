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
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

struct Message_1411D1500;
void sub_00000001411D1500(Message_1411D1500* pThis);   // 0x00000001411D1500

// A message with a string and one oneof: a number or one of three strings.
class Object_1411D1630 : public ::google::protobuf::Message
{
public:
    enum TypeCase { kField10 = 10, kField11 = 11, kField12 = 12, kField13 = 13, TYPE_NOT_SET = 0 };
    inline TypeCase type_case() const { return static_cast<TypeCase>(_oneof_case_[0]); }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline ::google::protobuf::string* mutable_field1() {
      set_has_field1();
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
    inline bool has_field11() const { return type_case() == kField11; }
    inline const ::google::protobuf::string& field11() const {
      if (has_field11()) {
        return *type_.field11_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field11() {
      if (!has_field11()) {
        clear_type_inline();
        set_has_field11();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field11_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field11_;
    }
    inline bool has_field12() const { return type_case() == kField12; }
    inline const ::google::protobuf::string& field12() const {
      if (has_field12()) {
        return *type_.field12_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field12() {
      if (!has_field12()) {
        clear_type_inline();
        set_has_field12();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field12_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field12_;
    }
    inline bool has_field13() const { return type_case() == kField13; }
    inline const ::google::protobuf::string& field13() const {
      if (has_field13()) {
        return *type_.field13_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field13() {
      if (!has_field13()) {
        clear_type_inline();
        set_has_field13();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field13_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field13_;
    }

    Object_1411D1630();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field10() { _oneof_case_[0] = 10; }
    inline void set_has_field11() { _oneof_case_[0] = 11; }
    inline void set_has_field12() { _oneof_case_[0] = 12; }
    inline void set_has_field13() { _oneof_case_[0] = 13; }
    inline void clear_type() { sub_00000001411D1500(reinterpret_cast<Message_1411D1500*>(this)); }
    // the same function, inlined where a string takes over
    __forceinline void clear_type_inline() {
      switch (type_case()) {
        case kField11: {
          if (void* pMemory = type_.field11_) {
            type_.field11_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        case kField12: {
          if (void* pMemory = type_.field12_) {
            type_.field12_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        case kField13: {
          if (void* pMemory = type_.field13_) {
            type_.field13_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
      }
      _oneof_case_[0] = 0;
    }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;            // 0x18
    union TypeUnion {
      ::google::protobuf::uint64 field10_;
      ::google::protobuf::string* field11_;
      ::google::protobuf::string* field12_;
      ::google::protobuf::string* field13_;
    } type_;                                       // 0x20
    ::google::protobuf::uint32 _oneof_case_[1];     // 0x28
};

// 0x00000001411D1630
bool Object_1411D1630::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
                input, this->mutable_field1()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field1(), ::google::protobuf::internal::WireFormat::PARSE, "field1"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // optional uint64 field10 = 10;
      case 10: {
        if (tag == 80) {
         parse_field10:
          clear_type();
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &type_.field10_)));
          set_has_field10();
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
                input, this->mutable_field11()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field11(), ::google::protobuf::internal::WireFormat::PARSE, "field11"));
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
                input, this->mutable_field12()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field12(), ::google::protobuf::internal::WireFormat::PARSE, "field12"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional string field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field13()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field13(), ::google::protobuf::internal::WireFormat::PARSE, "field13"));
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
  return true;
failure:
  return false;
#undef DO_
}
