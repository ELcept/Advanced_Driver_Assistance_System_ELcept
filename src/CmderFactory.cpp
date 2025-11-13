#include "CmderFactory.hpp"


namespace adas{

    std::list<std::function<void(PoseHandler& poseHandler)>> CmderFactory::GetCmders(const std::string& commands) const noexcept
    {
        std::list<std::function<void(PoseHandler& poseHandler)>> cmderList;

        for(const auto& cmdChar : commands){
            const auto it = cmderMap.find(cmdChar);
            if(it != cmderMap.end()){
                cmderList.push_back(it->second);
            }
        }

        return cmderList;
    }

}