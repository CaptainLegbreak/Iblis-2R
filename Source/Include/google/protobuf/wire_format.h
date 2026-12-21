// google::protobuf::internal::WireFormat as protobuf 2.6.1 declares it (BSD-3-Clause, Google Inc.), reduced to the
// functions generated code calls in this image, with their addresses. The full header needs the descriptor and
// reflection headers, which nothing here uses yet.
#pragma once
#include "google/protobuf/stubs/common.h"
#include "google/protobuf/wire_format_lite.h"

namespace google {
namespace protobuf {
namespace io {
class CodedInputStream;
class CodedOutputStream;
}
class UnknownFieldSet;

namespace internal {

class LIBPROTOBUF_EXPORT WireFormat {
 public:
  enum Operation {
    PARSE,
    SERIALIZE,
  };

  // Blizzard's build fails the parse on a string field that is not valid UTF-8 (protobuf 2.6.1's
  // VerifyUTF8StringNamedField only logs, with the text and its length): its parsers pass the field itself and
  // test the result, and only IsStructurallyValidUTF8 is left of it (0x14071D830).
  static inline bool VerifyUTF8StringNamedField(const string& value, Operation op, const char* field_name) {
    (void)op; (void)field_name;
    return IsStructurallyValidUTF8(value.data(), static_cast<int>(value.size()));
  }

  static bool SkipField(io::CodedInputStream* input, uint32 tag, UnknownFieldSet* unknown_fields);   // 0x0000000140A6C870

  static void SerializeUnknownFields(const UnknownFieldSet& unknown_fields, io::CodedOutputStream* output);   // 0x0000000140A6CB10
  static uint8* SerializeUnknownFieldsToArray(const UnknownFieldSet& unknown_fields, uint8* target);   // 0x0000000140A6CCA0

  // Out of line at 0x140A6CFB0; wire_format_ltcg.h has the body.
  static inline int ComputeUnknownFieldsSize(const UnknownFieldSet& unknown_fields);

 private:
  GOOGLE_DISALLOW_EVIL_CONSTRUCTORS(WireFormat);
};

}  // namespace internal
}  // namespace protobuf
}  // namespace google
