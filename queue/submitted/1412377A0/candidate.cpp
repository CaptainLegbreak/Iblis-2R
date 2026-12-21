// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_1412379A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1b() const { return field_1b_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_1c() const { return field_1c_; }
    inline bool has_field_1d() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_1d() const { return field_1d_; }
    inline bool has_field_1e() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_1e() const { return field_1e_; }
    inline bool has_field_1f() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_1f() const { return field_1f_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_field_21() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field_21() const { return field_21_; }
    inline bool has_field_22() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field_22() const { return field_22_; }
    inline bool has_field_23() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_23() const { return field_23_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_24() const { return field_24_; }
    inline bool has_field_25() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_25() const { return field_25_; }
    inline bool has_field_26() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline bool field_26() const { return field_26_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1A
    bool field_1b_;   // 0x1B
    bool field_1c_;   // 0x1C
    bool field_1d_;   // 0x1D
    bool field_1e_;   // 0x1E
    bool field_1f_;   // 0x1F
    bool field_20_;   // 0x20
    bool field_21_;   // 0x21
    bool field_22_;   // 0x22
    bool field_23_;   // 0x23
    bool field_24_;   // 0x24
    bool field_25_;   // 0x25
    bool field_26_;   // 0x26
};

// 0x00000001412377A0
::google::protobuf::uint8* Message_1412379A0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->field_18(), target);
  }

  // optional bool field_19 = 2;
  if (has_field_19()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_19(), target);
  }

  // optional bool field_1a = 3;
  if (has_field_1a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_1a(), target);
  }

  // optional bool field_1b = 4;
  if (has_field_1b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_1b(), target);
  }

  // optional bool field_1c = 5;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_1c(), target);
  }

  // optional bool field_1d = 6;
  if (has_field_1d()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_1d(), target);
  }

  // optional bool field_1e = 7;
  if (has_field_1e()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_1e(), target);
  }

  // optional bool field_1f = 8;
  if (has_field_1f()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->field_1f(), target);
  }

  // optional bool field_20 = 9;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->field_20(), target);
  }

  // optional bool field_21 = 10;
  if (has_field_21()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->field_21(), target);
  }

  // optional bool field_22 = 11;
  if (has_field_22()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->field_22(), target);
  }

  // optional bool field_23 = 12;
  if (has_field_23()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(12, this->field_23(), target);
  }

  // optional bool field_24 = 13;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(13, this->field_24(), target);
  }

  // optional bool field_25 = 14;
  if (has_field_25()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(14, this->field_25(), target);
  }

  // optional bool field_26 = 15;
  if (has_field_26()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(15, this->field_26(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
