/** @file */
#pragma once

#include "flagStacker/flag/flag.hpp"

#include <filesystem>

namespace by {

    /**
     * @ingroup flagStacker
     * @brief `--project`: the project to work on instead of the nearest one
     * @details not in every program, so one that needs it adds it.
     */
    class _nout projectFlag: public flag {
        BY(ME(projectFlag, flag))

    public:
        const nchar* getName() const override;
        const nchar* getDescription() const override;
        ncnt getArgCount() const override;

        void setDir(const std::string& dir);
        /**
         * @return the folder `--project` names, or the nearest one above workingDir that holds
         *         a manifest.stela. empty when there is none.
         */
        std::filesystem::path find(const std::filesystem::path& workingDir = std::filesystem::current_path()) const;

    protected:
        const strings& _getRegExpr() const override;
        res _onTake(const flagArgs& tray, stacker& s) override;

    private:
        std::string _dir;
    };
}
