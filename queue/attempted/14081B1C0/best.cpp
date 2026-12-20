// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"


// the message whose vtable at slot 0 has 0x000000014081AE50 (its deleting destructor)
class Object_14081AE50 : public ::google::protobuf::Message
{
public:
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
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline ::google::protobuf::string* mutable_field20() {
      set_has_field20();
      if (field20_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field20_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field20_;
    }
    inline const ::google::protobuf::string& field28() const { return *field28_; }
    inline ::google::protobuf::string* mutable_field28() {
      set_has_field28();
      if (field28_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field28_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field28_;
    }
    inline const ::google::protobuf::string& field16() const { return *field16_; }
    inline ::google::protobuf::string* mutable_field16() {
      set_has_field16();
      if (field16_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field16_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field16_;
    }

    Object_14081AE50();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field24() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field28() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field16() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field20_;
    ::google::protobuf::string* field28_;
    ::google::protobuf::string* field16_;
    bool field24_;
};

// 0x000000014081B1C0
bool Object_14081AE50::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // optional string field16 = 16;
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field16()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field16(), ::google::protobuf::internal::WireFormat::PARSE, "field16"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(162)) goto parse_field20;
        break;
      }

      // optional string field20 = 20;
      case 20: {
        if (tag == 162) {
         parse_field20:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field20()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field20(), ::google::protobuf::internal::WireFormat::PARSE, "field20"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_field24;
        break;
      }

      // optional bool field24 = 24;
      case 24: {
        if (tag == 192) {
         parse_field24:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field24_)));
          set_has_field24();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(226)) goto parse_field28;
        break;
      }

      // optional string field28 = 28;
      case 28: {
        if (tag == 226) {
         parse_field28:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field28()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field28(), ::google::protobuf::internal::WireFormat::PARSE, "field28"));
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
