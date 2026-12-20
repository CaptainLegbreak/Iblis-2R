// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_14119D6C0;
bool sub_00000001411ACDC0(::google::protobuf::io::CodedInputStream* input, Message_14119D6C0* value);   // 0x00000001411ACDC0
class Message_1411AC9B0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411AC9B0(::google::protobuf::io::CodedInputStream* input, Message_1411AC9B0* value);   // 0x00000001411AC9B0
class Sub_1411ACEE0_3;
Sub_1411ACEE0_3* sub_0000000140C31730(RepeatedPtrField_14015C740* pField);   // 0x0000000140C31730
// iblis: differs Sub_1411ACEE0_3 and Message_1411AC9B0 are one message: Add() makes what the reader reads
class Message_1411ACEE0;
bool sub_00000001411ACEE0(::google::protobuf::io::CodedInputStream* input, Message_1411ACEE0* value);   // 0x00000001411ACEE0
class Message_140C57F30;
Message_140C57F30* sub_00000001412BD010(RepeatedPtrField_14015C740* pField);   // 0x00000001412BD010
// iblis: differs Message_140C57F30 and Message_1411ACEE0 are one message: Add() makes what the reader reads

enum Object_1412B9F40_Field3 {
  Object_1412B9F40_Field3_1 = 1,
  Object_1412B9F40_Field3_3 = 3,
  Object_1412B9F40_Field3_4 = 4
};

inline bool Object_1412B9F40_Field3_IsValid(int value) {
  switch(value) {
    case 1:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001412B9F40 (its deleting destructor)
class Object_1412B9F40 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14119D6C0* mutable_field1();   // 0x0000000140C60B30
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline void set_field3(Object_1412B9F40_Field3 value) {
      assert(Object_1412B9F40_Field3_IsValid(value));
      set_has_field3();
      field3_ = value;
    }
    inline Message_1411AC9B0* add_field4() { return reinterpret_cast<Message_1411AC9B0*>(sub_0000000140C31730(&field4_)); }
    inline Message_1411ACEE0* add_field5() { return reinterpret_cast<Message_1411ACEE0*>(sub_00000001412BD010(&field5_)); }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline ::google::protobuf::string* mutable_field6() {
      set_has_field6();
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }

    Object_1412B9F40();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14119D6C0* field1_;
    ::google::protobuf::string* field2_;
    RepeatedPtrField_14015C740 field4_;
    RepeatedPtrField_14015C740 field5_;
    ::google::protobuf::string* field6_;
    Object_1412B9F40_Field3 field3_;
};

// 0x00000001412BA230
bool Object_1412B9F40::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14119D6C0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411ACDC0(input, mutable_field1()));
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
                input, this->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field2(), ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional enum Object_1412B9F40_Field3 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_1412B9F40_Field3_IsValid(value)) {
            set_field3(static_cast< Object_1412B9F40_Field3 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(3, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated Message_1411AC9B0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001411AC9B0(input, add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // repeated Message_1411ACEE0 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001411ACEE0(input, add_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional string field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field6()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field6(), ::google::protobuf::internal::WireFormat::PARSE, "field6"));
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
