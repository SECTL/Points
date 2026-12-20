module;
#include <vector>
#include <string>
#include <optional>
#include <cstdint>

export module business.logic;               // 模块声明

import storage.data;                        // 导入存储模块

export struct Result {
    bool is_success;
    std::string message;
};
export struct Version {
    int major;
    int minor;
    int patch;

    bool is_larger_than(const Version& other) const;
};

//----------------------
export namespace core
{
    class StudentBusiness {  
        std::vector<points::StudentData> cache_;
        std::vector<points::StudentData> ranking_cache_;
        bool is_dirty_ = true;
        void rebuild_cache();
    public:
        StudentBusiness();
        const std::vector<points::StudentData>& all();
        std::optional<points::StudentData> find(std::uint32_t id);
        std::uint32_t create(const StudentData &data) { return get_storage().students().create(data); }
        Result modify(const points::StudentData& student); // 不允许修改积分
        //-----
        std::vector<points::StudentData> get_ranking();
        Result apply_rule(const std::vector<std::uint32_t>& student_ids, const std::uint32_t& rule_id);
        Result redeem_gift(const std::vector<std::uint32_t>& student_ids, const std::uint32_t& gift_id);
    };

    class RuleBusiness {  
        std::vector<points::RuleData> cache_;
        bool is_dirty_ = true;
        void rebuild_cache();
    public:
        RuleBusiness();
        const std::vector<points::RuleData>& all();
        std::optional<points::RuleData> find(std::uint32_t id);
        std::uint32_t create(const RuleData &data) { return get_storage().rules().create(data); }
        Result modify(const points::RuleData& rule);
    };

    class GiftBusiness {  
        std::vector<points::GiftData> cache_;
        bool is_dirty_ = true;
        void rebuild_cache();
    public:
        GiftBusiness();
        const std::vector<points::GiftData>& all();
        std::optional<points::GiftData> find(std::uint32_t id);
        std::uint32_t create(const GiftData &data) { return get_storage().gifts().create(data); }
        Result modify(const points::GiftData& gift);
    };
    
    struct Business_Provider{
        StudentBusiness students;
        RuleBusiness rules;
        GiftBusiness gifts;
    };
    
    Business_Provider& business();

    // class Updater{
    // private:
    //     Version current_version_;
    // public:
    //     Result check_for_update();
    //     bool update();
    // }
    
    // 初始化
    void init();

    // 写入磁盘
    void write_to_disk();
