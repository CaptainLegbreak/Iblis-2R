// A protobuf 2.6 generated message's ByteSize
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

// the message's extensions: google::protobuf::internal::ExtensionSet
class Extensions
{
public:
    int ByteSize() const;   // 0x0000000140A32D00
private:
    char aUnknown00[0x28];
};

class Message_141115460 : public ::google::protobuf::Message
{
public:
};

namespace google {
namespace protobuf {
namespace internal {
template <>
int WireFormatLite::MessageSizeNoVirtual<Message_141115460>(const Message_141115460& value);   // 0x0000000141115460
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141220940 : public ::google::protobuf::Message
{
public:
    int ByteSize() const;   // 0x0000000141220940
};

class Message_141217790 : public ::google::protobuf::Message
{
public:
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_78() const { return field_78_; }
    inline bool has_field_7c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field_7c() const { return field_7c_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_80() const { return *field_80_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_88() const { return *field_88_; }
    inline bool has_bit8() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool has_bit9() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_141115460& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const Message_141220940& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    Extensions _extensions_;
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::RepeatedPtrField< Message_141115460 > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_141220940 > field_60_;   // 0x60
    ::google::protobuf::uint32 field_78_;   // 0x78
    ::google::protobuf::int32 field_7c_;   // 0x7C
    ::google::protobuf::string* field_80_;   // 0x80
    ::google::protobuf::string* field_88_;   // 0x88
};

// 0x0000000141217790
int Message_141217790::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32
    if (has_field_40()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_40());
    }

    // optional uint32
    if (has_field_44()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_44());
    }

    // optional uint32
    if (has_field_78()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->field_78());
    }

    // optional int32
    if (has_field_7c()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->field_7c());
    }

    // optional string
    if (has_field_80()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_80());
    }

    // optional string
    if (has_field_88()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field_88());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional fixed32
    if (has_bit8()) {
      total_size += 1 + 4;
    }

    // optional bool
    if (has_bit9()) {
      total_size += 1 + 1;
    }

  }
  // repeated .Message_141115460
  total_size += 1 * this->field_48_size();
  for (int i = 0; i < this->field_48_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_48(i));
  }

  // repeated .Message_141220940
  total_size += 1 * this->field_60_size();
  for (int i = 0; i < this->field_60_size(); i++) {
    total_size += ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->field_60(i));
  }

  total_size += _extensions_.ByteSize();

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
