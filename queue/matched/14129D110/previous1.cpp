// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted by
// tools/pbserialize.py from the tags and writers of the original).
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_14129D110 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const ::google::protobuf::Message& field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline ::google::protobuf::uint32 field_30(int index) const { return field_30_.Get(index); }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::Message& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14129D110* default_instance_;   // 0x0000000141E10430
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_30_;   // 0x30
    mutable int _field_30_cached_byte_size_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
    ::google::protobuf::Message* field_50_;   // 0x50
};

// 0x000000014129D110
void Message_14129D110::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated message field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(i), output);
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (output) { _ReadWriteBarrier(); }

  }

  // repeated uint32 field_30 = 2 [packed = true];
  if (this->field_30_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(2, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_30_cached_byte_size_);
  }
  for (int i = 0; i < this->field_30_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_30(i), output);
  }

  // optional uint64 field_48 = 3;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      3, this->field_48(), output);
  }

  // optional message field_50 = 4;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_50(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
