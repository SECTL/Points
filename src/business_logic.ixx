module;
#include <vector>
#include <string>

export module business.logic;               // 模块声明

import storage.data;                        // 导入存储模块

export struct Result {
    bool is_success;
    std::string message;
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
        std::optional<StudentData> find(std::uint32_t id);
        Result modify(const points::StudentData& student); // 不允许修改积分
        //-----
        std::vector<pthreadlocinfo::StudentData> get_ranking();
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
        std::optional<RuleData> find(std::uint32_t id);
        Result modify(const points::RuleData& rule);
    };

    class GiftBusiness {  
        std::vector<points::GiftData> cache_;
        bool is_dirty_ = true;
        void rebuild_cache();
    public:
        GiftBusiness();
        const std::vector<points::GiftData>& all();
        std::optional<GiftData> find(std::uint32_t id);
        Result modify(const points::GiftData& gift);
    };
    
    struct Business_Provider{
        StudentBusiness students;
        RuleBusiness rules;
        GiftBusiness gifts;
    };
    Entity_Provider& business();
    
    // 初始化
    void init();

    // 写入磁盘
    void write_to_disk();
