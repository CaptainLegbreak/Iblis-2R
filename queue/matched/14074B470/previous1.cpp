// A protobuf 2.6 generated message: ByteSize as protoc 2.6.1 writes it (drafted by tools/pbsize.py
// from the class in its parser's unit, 0x14074A440).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_ltcg.h"

bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the message whose vtable at slot 0 has 0x000000014074A230 (its deleting destructor)
class Object_14074A230 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field3() const { return field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field5() const { return field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::int32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field8() const { return field8_; }
    inline bool has_field9() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::int32 field9() const { return field9_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field10() const { return field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::int32 field11() const { return field11_; }
    inline bool has_field12() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::int32 field12() const { return field12_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::int32 field13() const { return field13_; }
    inline bool has_field14() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::int32 field14() const { return field14_; }
    inline bool has_field15() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::int32 field15() const { return field15_; }
    inline bool has_field16() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline ::google::protobuf::int32 field16() const { return field16_; }
    inline bool has_field17() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::int32 field17() const { return field17_; }
    inline bool has_field18() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::int32 field18() const { return field18_; }
    inline bool has_field19() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::int32 field19() const { return field19_; }
    inline bool has_field20() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::int32 field20() const { return field20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline ::google::protobuf::string* mutable_field4() {
      set_has_field4();
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }

    Object_14074A230();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014074A440
    int ByteSize() const;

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

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field1_;
    ::google::protobuf::int32 field2_;
    ::google::protobuf::string* field4_;
    ::google::protobuf::int32 field3_;
    ::google::protobuf::uint32 field5_;
    ::google::protobuf::int32 field6_;
    ::google::protobuf::int32 field7_;
    ::google::protobuf::int32 field8_;
    ::google::protobuf::int32 field9_;
    ::google::protobuf::int32 field10_;
    ::google::protobuf::int32 field11_;
    ::google::protobuf::int32 field12_;
    ::google::protobuf::int32 field13_;
    ::google::protobuf::int32 field14_;
    ::google::protobuf::int32 field15_;
    ::google::protobuf::int32 field16_;
    ::google::protobuf::int32 field17_;
    ::google::protobuf::int32 field18_;
    ::google::protobuf::int32 field19_;
    ::google::protobuf::int32 field20_;
};

// 0x000000014074B470
int Object_14074A230::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional int32 field1 = 1;
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field1());
    }

    // optional int32 field2 = 2;
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field2());
    }

    // optional int32 field3 = 3;
    if (has_field3()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field3());
    }

    // optional string field4 = 4;
    if (has_field4()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field4());
    }

    // optional uint32 field5 = 5;
    if (has_field5()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field5());
    }

    // optional int32 field6 = 6;
    if (has_field6()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field6());
    }

    // optional int32 field7 = 7;
    if (has_field7()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field7());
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

    // optional int32 field11 = 11;
    if (has_field11()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field11());
    }

    // optional int32 field12 = 12;
    if (has_field12()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field12());
    }

    // optional int32 field13 = 13;
    if (has_field13()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field13());
    }

    // optional int32 field14 = 14;
    if (has_field14()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field14());
    }

    // optional int32 field15 = 15;
    if (has_field15()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field15());
    }

    // optional int32 field16 = 16;
    if (has_field16()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field16());
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional int32 field17 = 17;
    if (has_field17()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field17());
    }

    // optional int32 field18 = 18;
    if (has_field18()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field18());
    }

    // optional int32 field19 = 19;
    if (has_field19()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field19());
    }

    // optional int32 field20 = 20;
    if (has_field20()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field20());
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
