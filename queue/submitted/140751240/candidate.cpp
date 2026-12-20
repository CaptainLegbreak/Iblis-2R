// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60

class Object_1407510D0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1407510D0();
    virtual ~Object_1407510D0() {}

    Object_1407510D0* New() const;   // 0x0000000140751140
    void Clear();   // 0x00000001407511C0
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x00000001407517F0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x0000000140751550
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x00000001407516D0
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000140751980
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000140751CB0

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field1_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::int32 field4_;
    bool field5_;
    bool field6_;
    bool field7_;
};

// 0x0000000140751240
bool Object_1407510D0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_((sub_0000000140711F50(input, &field1_)));
          set_has_field1();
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
          DO_((sub_0000000140711F50(input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140711F50(input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional int32 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((sub_000000014071FC60(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional bool field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional bool field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field6_)));
          set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional bool field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field7_)));
          set_has_field7();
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
