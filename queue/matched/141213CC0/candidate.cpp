// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it: one repeated message, an
// extension range and the unknown fields.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

struct ExtensionSet_141221170
{
    char aData[0x28];
};
// ExtensionSet::SerializeWithCachedSizes: writes the extensions whose field numbers fall in [nStart, nEnd)
void sub_0000000140A32C30(ExtensionSet_141221170* pSet, int nStart, int nEnd, void* pOutput);   // 0x0000000140A32C30

class Message_141213CC0 : public ::google::protobuf::Message
{
public:
    inline int field_40_size() const { return field_40_.size(); }
    inline const ::google::protobuf::Message& field_40(int index) const { return field_40_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    mutable ExtensionSet_141221170 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_40_;   // 0x40
};

// 0x0000000141213CC0
void Message_141213CC0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated message field_40 = 1;
  for (int i = 0; i < this->field_40_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_40(i), output);
  }

  // Extension range [100, 10000)
  sub_0000000140A32C30(&_extensions_, 100, 10000, output);

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
