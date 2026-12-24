// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
class Message_14075B8D0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14075D240
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_000000014075D120(::google::protobuf::io::CodedInputStream* input, Message_14075B8D0* value);   // 0x000000014075D120
struct Message_14075D240;
Message_14075D240* sub_000000014075D240(RepeatedPtrField_14075D240* pField);   // 0x000000014075D240
class Message_14073FB60;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Message_14073FB60* value);   // 0x0000000140724C10

// the message whose vtable at slot 0 has 0x0000000140D7DD10 (its deleting destructor)
class Object_140D7DD10 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    inline Message_14075B8D0* add_field2() { return ((Message_14075B8D0*)sub_000000014075D240(&field2_)); }
    inline Message_14075B8D0* add_field3() { return ((Message_14075B8D0*)sub_000000014075D240(&field3_)); }
    Message_14073FB60* mutable_field6();   // 0x0000000140C82400

    Object_140D7DD10();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    RepeatedPtrField_14075D240 field2_;
    RepeatedPtrField_14075D240 field3_;
    ::google::protobuf::uint64 field4_;
    ::google::protobuf::uint64 field5_;
    Message_14073FB60* field6_;
};

// 0x0000000140D7DF10
bool Object_140D7DD10::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_140748F50 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001407130C0(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated Message_14075B8D0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014075D120(input, add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated Message_14075B8D0 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_000000014075D120(input, add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional uint64 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint64 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_14073FB60 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000140724C10(input, mutable_field6()));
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
