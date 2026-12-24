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

class Message_141154130 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141154130>(int field_number, const Message_141154130& value, uint8* target);   // 0x0000000141154050
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141128600 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141128600>(int field_number, const Message_141128600& value, uint8* target);   // 0x0000000141128520
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14114FED0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_141154130& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_141154130& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_141128600& field_38(int index) const { return field_38_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14114FED0* default_instance_;   // 0x0000000141D20A28
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    Message_141154130* field_20_;   // 0x20
    Message_141154130* field_28_;   // 0x28
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
    ::google::protobuf::RepeatedPtrField< Message_141128600 > field_38_;   // 0x38
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
};

// 0x000000014114FD60
::google::protobuf::uint8* Message_14114FED0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(1, this->field_18(), target);
  }

  // optional .Message_141154130 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // optional .Message_141154130 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_28(), target);
  }

  // optional uint32 field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->field_30(), target);
  }

  // optional fixed32 field_34 = 5;
  if (has_field_34()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(5, this->field_34(), target);
  }

  // repeated .Message_141128600 field_38 = 6;
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_38(i), target);
  }

  // optional uint64 field_50 = 7;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(7, this->field_50(), target);
  }

  // optional uint64 field_58 = 8;
  if (has_field_58()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(8, this->field_58(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
