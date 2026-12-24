// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"

class Message_14110A390;
bool sub_000000014110A390(::google::protobuf::io::CodedInputStream* input, Message_14110A390* value);   // 0x000000014110A390
class Message_141114550;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct Array_1409EF5D0
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141115240(::google::protobuf::io::CodedInputStream* input, Message_141114550* value);   // 0x0000000141115240
struct Message_140BB67C0;
Message_140BB67C0* sub_000000014109B460(Array_1409EF5D0* pField);   // 0x000000014109B460
class Message_14113DC10;
bool sub_000000014113DC10(::google::protobuf::io::CodedInputStream* input, Message_14113DC10* value);   // 0x000000014113DC10

// the message whose vtable at slot 0 has 0x00000001411D00F0 (its deleting destructor)
class Object_1411D00F0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14110A390* mutable_field1();   // 0x00000001410642B0
    Message_14110A390* mutable_field2();   // 0x000000014109A180
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }
    inline Message_141114550* add_field4() { return ((Message_141114550*)sub_000000014109B460(&field4_)); }
    Message_14110A390* mutable_field5();   // 0x00000001411CDB90
    Message_14110A390* mutable_field6();   // 0x000000014109A210
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline ::google::protobuf::string* mutable_field7() {
      set_has_field7();
      if (field7_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field7_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field7_;
    }
    inline const ::google::protobuf::string& field8() const { return *field8_; }
    inline ::google::protobuf::string* mutable_field8() {
      set_has_field8();
      if (field8_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field8_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field8_;
    }
    Message_14113DC10* mutable_field10();   // 0x00000001411CDC20

    Object_1411D00F0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14110A390* field1_;
    Message_14110A390* field2_;
    ::google::protobuf::string* field3_;
    Array_1409EF5D0 field4_;
    Message_14110A390* field5_;
    Message_14110A390* field6_;
    ::google::protobuf::string* field7_;
    ::google::protobuf::string* field8_;
    Message_14113DC10* field10_;
};

// 0x00000001411D0570
bool Object_1411D00F0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14110A390 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014110A390(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14110A390 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014110A390(input, mutable_field2()));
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
                input, this->mutable_field3()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field3(), ::google::protobuf::internal::WireFormat::PARSE, "field3"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated Message_141114550 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000141115240(input, add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_14110A390 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_000000014110A390(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_14110A390 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_000000014110A390(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // optional string field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field7()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field7(), ::google::protobuf::internal::WireFormat::PARSE, "field7"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional string field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field8()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field8(), ::google::protobuf::internal::WireFormat::PARSE, "field8"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional Message_14113DC10 field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_000000014113DC10(input, mutable_field10()));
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
