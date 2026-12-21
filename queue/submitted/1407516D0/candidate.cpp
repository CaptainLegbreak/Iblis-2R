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

class Object_1407510D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_28() const { return field_28_; }
    inline bool has_field_29() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_29() const { return field_29_; }
    inline bool has_field_2a() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_2a() const { return field_2a_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::int32 field_24_;   // 0x24
    bool field_28_;   // 0x28
    bool field_29_;   // 0x29
    bool field_2a_;   // 0x2A
};

// 0x00000001407516D0
::google::protobuf::uint8* Object_1407510D0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_18(), target);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_1c(), target);
  }

  // optional uint32 field_20 = 3;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_20(), target);
  }

  // optional int32 field_24 = 4;
  if (has_field_24()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(4, this->field_24(), target);
  }

  // optional bool field_28 = 5;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_28(), target);
  }

  // optional bool field_29 = 6;
  if (has_field_29()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_29(), target);
  }

  // optional bool field_2a = 7;
  if (has_field_2a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_2a(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
