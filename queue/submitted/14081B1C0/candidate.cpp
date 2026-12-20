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
    inline const ::google::protobuf::string& field100() const { return *field100_; }
    inline ::google::protobuf::string* mutable_field100() {
      set_has_field100();
      if (field100_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field100_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field100_;
    }
    inline const ::google::protobuf::string& field300() const { return *field300_; }
    inline ::google::protobuf::string* mutable_field300() {
      set_has_field300();
      if (field300_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field300_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field300_;
    }
    inline const ::google::protobuf::string& field400() const { return *field400_; }
    inline ::google::protobuf::string* mutable_field400() {
      set_has_field400();
      if (field400_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field400_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field400_;
    }

    Object_14081AE50();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field100() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field200() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field300() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field400() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field100_;
    ::google::protobuf::string* field300_;
    ::google::protobuf::string* field400_;
    bool field200_;
};

// 0x000000014081B1C0
bool Object_14081AE50::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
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
        if (input->ExpectTag(802)) goto parse_field100;
        break;
      }

      // optional string field100 = 100;
      case 100: {
        if (tag == 802) {
         parse_field100:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field100()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field100(), ::google::protobuf::internal::WireFormat::PARSE, "field100"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(1600)) goto parse_field200;
        break;
      }

      // optional bool field200 = 200;
      case 200: {
        if (tag == 1600) {
         parse_field200:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field200_)));
          set_has_field200();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(2402)) goto parse_field300;
        break;
      }

      // optional string field300 = 300;
      case 300: {
        if (tag == 2402) {
         parse_field300:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field300()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field300(), ::google::protobuf::internal::WireFormat::PARSE, "field300"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(3202)) goto parse_field400;
        break;
      }

      // optional string field400 = 400;
      case 400: {
        if (tag == 3202) {
         parse_field400:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field400()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field400(), ::google::protobuf::internal::WireFormat::PARSE, "field400"));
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
