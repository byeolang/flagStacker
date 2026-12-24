#include "flagStacker/output/stelaReporter.hpp"
#include "flagStacker/output/cmdErrCode.hpp"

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

    namespace {
        arrStela* _makeErrs(const cmdRes& res) {
            cmdErrs errs = res.getErrs();
            // a program may end with nothing but a status, and a reader still needs a code to check.
            if(errs.len() <= 0) errs.add(cmdErrCode::EXITED.with(std::to_string(res.getStatus())));

            auto* ret = new arrStela("errors");
            for(const cmdErr& e: errs) {
                auto* elem = new defStela(std::to_string(ret->len()));
                elem->put(new strStela(e.getCode(), "code"));
                elem->put(new strStela(e.getMsg(), "message"));
                ret->put(elem);
            }
            return ret;
        }
    }

    const nchar* me::getName() const { return "stela"; }

    void me::write(const cmdRes& res, std::ostream& out, std::ostream&) const {
        const nbool ok = res.isOk();
        defStela root("root");
        root.put(new numStela(SCHEMA_VER, "schemaVer"));
        root.put(new boolStela(ok, "success"));
        if(!res.getMessage().empty()) root.put(new strStela(res.getMessage(), "message"));
        if(!ok) root.put(_makeErrs(res));
        for(const auto& detail: res.getDetails())
            root.put(*detail);
        out << responseWriter().write(root);
    }
} // namespace by
