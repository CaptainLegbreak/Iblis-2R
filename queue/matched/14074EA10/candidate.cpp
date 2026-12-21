// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14074D700).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60

class Object_14074D530 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::int32 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field10() const { return field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field12() const { return field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint32 field13() const { return field13_; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field14() const { return field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field15() const { return field15_; }
    inline bool has_field16() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline ::google::protobuf::uint32 field16() const { return field16_; }
    inline bool has_field17() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::uint32 field17() const { return field17_; }
    inline bool has_field18() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::uint32 field18() const { return field18_; }
    inline bool has_field19() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::uint32 field19() const { return field19_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::uint32 field20() const { return field20_; }
    inline bool has_field21() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline ::google::protobuf::uint32 field21() const { return field21_; }
    inline bool has_field22() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline ::google::protobuf::uint32 field22() const { return field22_; }
    inline bool has_field23() const { return (_has_bits_[0] & 0x00400000u) != 0; }
    inline ::google::protobuf::int32 field23() const { return field23_; }
    inline bool has_field24() const { return (_has_bits_[0] & 0x00800000u) != 0; }
    inline bool has_field25() const { return (_has_bits_[0] & 0x01000000u) != 0; }
    inline ::google::protobuf::uint32 field25() const { return field25_; }
    inline bool has_field26() const { return (_has_bits_[0] & 0x02000000u) != 0; }
    inline ::google::protobuf::uint32 field26() const { return field26_; }
    inline bool has_field27() const { return (_has_bits_[0] & 0x04000000u) != 0; }
    inline ::google::protobuf::uint32 field27() const { return field27_; }
    inline bool has_field28() const { return (_has_bits_[0] & 0x08000000u) != 0; }
    inline ::google::protobuf::uint32 field28() const { return field28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14074D530();
    virtual ~Object_14074D530() {}

    Object_14074D530* New() const;   // 0x000000014074D5A0
    void Clear();   // 0x000000014074D640
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014074D700
    int ByteSize() const;
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014074E160
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014074E620
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x000000014074F160
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x000000014074F6C0

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000200u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000400u; }
    inline void set_has_field12() { _has_bits_[0] |= 0x00000800u; }
    inline void set_has_field13() { _has_bits_[0] |= 0x00001000u; }
    inline void set_has_field14() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00004000u; }
    inline void set_has_field16() { _has_bits_[0] |= 0x00008000u; }
    inline void set_has_field17() { _has_bits_[0] |= 0x00010000u; }
    inline void set_has_field18() { _has_bits_[0] |= 0x00020000u; }
    inline void set_has_field19() { _has_bits_[0] |= 0x00040000u; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00080000u; }
    inline void set_has_field21() { _has_bits_[0] |= 0x00100000u; }
    inline void set_has_field22() { _has_bits_[0] |= 0x00200000u; }
    inline void set_has_field23() { _has_bits_[0] |= 0x00400000u; }
    inline void set_has_field24() { _has_bits_[0] |= 0x00800000u; }
    inline void set_has_field25() { _has_bits_[0] |= 0x01000000u; }
    inline void set_has_field26() { _has_bits_[0] |= 0x02000000u; }
    inline void set_has_field27() { _has_bits_[0] |= 0x04000000u; }
    inline void set_has_field28() { _has_bits_[0] |= 0x08000000u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field1_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
    ::google::protobuf::int32 field8_;
    ::google::protobuf::int32 field9_;
    ::google::protobuf::int32 field10_;
    ::google::protobuf::uint32 field12_;
    bool field6_;
    bool field7_;
    bool field11_;
    bool field24_;
    ::google::protobuf::uint32 field13_;
    ::google::protobuf::uint32 field14_;
    ::google::protobuf::uint32 field15_;
    ::google::protobuf::uint32 field16_;
    ::google::protobuf::uint32 field17_;
    ::google::protobuf::uint32 field18_;
    ::google::protobuf::uint32 field19_;
    ::google::protobuf::uint32 field20_;
    ::google::protobuf::uint32 field21_;
    ::google::protobuf::uint32 field22_;
    ::google::protobuf::int32 field23_;
    ::google::protobuf::uint32 field25_;
    ::google::protobuf::uint32 field26_;
    ::google::protobuf::uint32 field27_;
    ::google::protobuf::uint32 field28_;
};

// 0x000000014074EA10
int Object_14074D530::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field1());
    }

    // optional uint32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field2());
    }

    // optional uint32 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field3());
    }

    // optional uint32 field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field4());
    }

    // optional uint32 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field5());
    }

    // optional bool field6 = 6;
    if (has_field6()) {
      total_size += 1 + 1;
    }

    // optional bool field7 = 7;
    if (has_field7()) {
      total_size += 1 + 1;
    }

    // optional int32 field8 = 8;
    if (has_field8()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field8());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional int32 field9 = 9;
    if (has_field9()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field9());
    }

    // optional int32 field10 = 10;
    if (has_field10()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field10());
    }

    // optional bool field11 = 11;
    if (has_field11()) {
      total_size += 1 + 1;
    }

    // optional uint32 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field12());
    }

    // optional uint32 field13 = 13;
    if (has_field13()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field13());
    }

    // optional uint32 field14 = 14;
    if (has_field14()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field14());
    }

    // optional uint32 field15 = 15;
    if (has_field15()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field15());
    }

    // optional uint32 field16 = 16;
    if (has_field16()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field16());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional uint32 field17 = 17;
    if (has_field17()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field17());
    }

    // optional uint32 field18 = 18;
    if (has_field18()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field18());
    }

    // optional uint32 field19 = 19;
    if (has_field19()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field19());
    }

    // optional uint32 field20 = 20;
    if (has_field20()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field20());
    }

    // optional uint32 field21 = 21;
    if (has_field21()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field21());
    }

    // optional uint32 field22 = 22;
    if (has_field22()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field22());
    }

    // optional int32 field23 = 23;
    if (has_field23()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field23());
    }

    // optional bool field24 = 24;
    if (has_field24()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    // optional uint32 field25 = 25;
    if (has_field25()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field25());
    }

    // optional uint32 field26 = 26;
    if (has_field26()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field26());
    }

    // optional uint32 field27 = 27;
    if (has_field27()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field27());
    }

    // optional uint32 field28 = 28;
    if (has_field28()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field28());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
