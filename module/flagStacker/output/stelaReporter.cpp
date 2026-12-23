#include "flagStacker/output/stelaReporter.hpp"

#include <stela/visitor/writer/stelaWriter.hpp>

namespace by {
    BY(DEF_ME(stelaReporter))

    namespace {
        // stela writes string values verbatim between quotes. Its scanner accepts decimal
        // escapes and consumes all following digits, so escape adjacent digits individually too.
        class responseWriter: public stelaWriter {
        protected:
            using stelaWriter::onVisit;

            nbool onVisit(const stelaVisitInfo& info, strStela& value) override {
                std::string escaped;
                nbool afterEscape = false;
                for(unsigned char c: value.asStr()) {
                    afterEscape = c < ' ' || c == '"' || c == '\\' || c == '$' || (afterEscape && c >= '0' && c <= '9');
                    if(afterEscape) escaped += "\\" + std::to_string(c);
                    else escaped += c;
                }

                strStela literal(escaped, value.getName());
                return stelaWriter::onVisit(info, literal);
            }
        };
    }

    const nchar* me::getName() const { return "stela"; }

    void me::write(const cmdResult& res, std::ostream& out, std::ostream&) const {
        const nbool ok = res.isOk();
        defStela root("root");
        root.put(new numStela(SCHEMA_VER, "schemaVer"));
        root.put(new boolStela(ok, "success"));

        defStela* block = &root;
        if(!ok) {
            block = new defStela("error");
            root.put(block);
            block->put(new strStela(res.getCode().empty() ? "FAILED" : res.getCode(), "code"));
        }
        if(!res.getMessage().empty()) block->put(new strStela(res.getMessage(), "message"));
        for(const auto& detail: res.getDetails())
            block->put(*detail);
        out << responseWriter().write(root);
    }
} // namespace by
