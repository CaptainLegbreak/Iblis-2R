// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (written from the tags, readers
// and accessors the original uses).
// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches this global.
struct IAllocator;
static IAllocator* g_pAllocator;   // 0x0000000141F2E780
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

struct Message_1411C6FE0;
void sub_00000001411C6FE0(Message_1411C6FE0* pThis);   // 0x00000001411C6FE0

// A message that is one oneof: a bool, a number, a string or bytes.
class Object_1411C70E0 : public ::google::protobuf::Message
{
public:
    enum TypeCase { kField1 = 1, kField2 = 2, kField3 = 3, kField4 = 4, kField5 = 5, kField6 = 6, TYPE_NOT_SET = 0 };
    inline TypeCase type_case() const { return static_cast<TypeCase>(_oneof_case_[0]); }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline bool has_field4() const { return type_case() == kField4; }
    inline const ::google::protobuf::string& field4() const {
      if (has_field4()) {
        return *type_.field4_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field4() {
      if (!has_field4()) {
        clear_type_inline();
        set_has_field4();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field4_;
    }
    inline bool has_field5() const { return type_case() == kField5; }
    inline const ::google::protobuf::string& field5() const {
      if (has_field5()) {
        return *type_.field5_;
      }
      return ::google::protobuf::internal::GetEmptyStringAlreadyInited();
    }
    inline ::google::protobuf::string* mutable_field5() {
      if (!has_field5()) {
        clear_type_inline();
        set_has_field5();
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        type_.field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return type_.field5_;
    }

    Object_1411C70E0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _oneof_case_[0] = 1; }
    inline void set_has_field2() { _oneof_case_[0] = 2; }
    inline void set_has_field3() { _oneof_case_[0] = 3; }
    inline void set_has_field4() { _oneof_case_[0] = 4; }
    inline void set_has_field5() { _oneof_case_[0] = 5; }
    inline void set_has_field6() { _oneof_case_[0] = 6; }
    inline void clear_type() { sub_00000001411C6FE0(reinterpret_cast<Message_1411C6FE0*>(this)); }
    // the same function, inlined where a string takes over
    __forceinline void clear_type_inline() {
      switch (type_case()) {
        case kField4: {
          if (void* pMemory = type_.field4_) {
            type_.field4_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
        case kField5: {
          if (void* pMemory = type_.field5_) {
            type_.field5_->~String_140035890();
            GetAllocator()->Free(pMemory);
          }
          break;
        }
      }
      _oneof_case_[0] = 0;
    }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    mutable int _cached_size_;
    union TypeUnion {
      bool field1_;
      ::google::protobuf::int64 field2_;
      double field3_;
      ::google::protobuf::string* field4_;
      ::google::protobuf::string* field5_;
      ::google::protobuf::uint64 field6_;
    } type_;                                       // 0x18
    ::google::protobuf::uint32 _oneof_case_[1];     // 0x20
};

// 0x00000001411C70E0
bool Object_1411C70E0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional bool field1 = 1;
      case 1: {
        if (tag == 8) {
          clear_type();
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &type_.field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional int64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          clear_type();
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(
                 input, &type_.field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(25)) goto parse_field3;
        break;
      }

      // optional double field3 = 3;
      case 3: {
        if (tag == 25) {
         parse_field3:
          clear_type();
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   double, ::google::protobuf::internal::WireFormatLite::TYPE_DOUBLE>(
                 input, &type_.field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional string field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field4()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field4(), ::google::protobuf::internal::WireFormat::PARSE, "field4"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional bytes field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, this->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional uint64 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          clear_type();
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &type_.field6_)));
          set_has_field6();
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
