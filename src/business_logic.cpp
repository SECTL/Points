module;
#include <vector>
#include <string>

module business.logic;
import storage.data;

namespace{
    points::DataStorage& get_storage(){
        static points::DataStorage storage;
        return storage;
    }
}

// ---- class StudentBusiness ----
void core::StudentBusiness::rebuild_cache(){
    cache_ = get_storage().students().all();

    auto ranking_cache = cache_;
    std::sort(ranking_cache.begin(), ranking_cache.end(), [](const points::StudentData& a, const points::StudentData& b){
        return a.score > b.score;
    });
    ranking_cache_ = ranking_cache;
    is_dirty_ = false;
}

core::StudentBusiness::StudentBusiness(){
    rebuild_cache();;
}

const std::vector<points::StudentData>& core::StudentBusiness::all(){
    if(is_dirty_) rebuild_cache();
    return cache_;
};

std::optional<StudentData> find(std::uint32_t id){ return get_storage().students(id); }

Result core::StudentBusiness::modify(const points::StudentData& student){ // 不允许修改积分
    auto student_id = student.id;
    auto student_opt = business().students().find(student_id);
    if(!student_opt.has_value())return {false, "成员不存在"};

    auto& student_data = student_opt.value();
    if(student.score != student_data.score ||
        student.old_score != student_data.old_score ||
        student.rank != student_data.rank ||
        student.old_rank != student_data.old_rank)
        {
        return {false, "此处不允许修改积分，请联系开发者。"};
    }
    bool is_success = get_storage().students().update(student_id, student);
    if(is_success){
        is_dirty_ = true;
        core::write_to_disk();
        return {is_success, "成员信息修改成功"};
    }
    return {false, "成员信息修改失败"};
}

std::vector<points::StudentData> core::StudentBusiness::get_ranking(){
    if(is_dirty_) rebuild_cache();
    return ranking_cache_;
}

Result core::StudentBusiness::apply_rule(
    const std::vector<std::uint32_t>& student_ids, 
    const std::uint32_t& rule_id)
    {
    auto rule_opt = business().rules().find(rule_id);
    if(!rule_opt.has_value()) return {false, "规则不存在"};
    auto& rule = rule_opt.value();
    std::string students_not_found;// 记录的不存在学生ID
    std::string students_failed;// 记录失败的学生ID
    for(auto& student_id : student_ids){
        auto student_opt = get_storage().students().find(student_id);
        if(!student_opt.has_value()){
            students_not_found += std::to_string(student_id) + " ";
            continue;
        }
        else{
            auto& student = student_opt.value();
            student.score += rule.delta;
            bool is_success = get_storage().students().update(student_id, student);
            if(!is_success) students_failed += std::to_string(student_id) + " ";
        }
    }
    if(students_not_found.empty() && students_failed.empty()){
        is_dirty_ = true;
        core::write_to_disk();
        return {true, "规则应用成功"};
    }
    else if(!(!students_not_found.empty() && !students_failed.empty())){
        is_dirty_ = true;
        core::write_to_disk();
    }
    return {false, "规则应用失败，不存在的学生ID：" + students_not_found + "，更新失败的学生ID：" + students_failed};
}

Result core::StudentBusiness::redeem_gift(const std::vector<std::uint32_t>& student_ids, const std::uint32_t& gift_id){
    auto gift_opt = business().gifts().find(gift_id);
    if(!gift_opt.has_value()) return {false, "礼品不存在"};
    auto& gift = gift_opt.value();
    std::string students_not_found;// 记录的不存在学生ID
    std::string students_failed;// 记录失败的学生ID
    for(auto& student_id : student_ids){
        auto student_opt = get_storage().students().find(student_id);
        if(!student_opt.has_value()){
            students_not_found += std::to_string(student_id) + " ";
            continue;
        }
        else{
            auto& student = student_opt.value();
            student.score -= gift.delta;
            bool is_success = get_storage().students().update(student_id, student);
            if(!is_success) students_failed += std::to_string(student_id) + " ";
        }
    }
    if(students_not_found.empty() && students_failed.empty()){
        is_dirty_ = true;
        core::write_to_disk();
        return {true, "礼品兑换成功"};
    }
    else if(!(!students_not_found.empty() && !students_failed.empty())){
        is_dirty_ = true;
        core::write_to_disk();
    }
    return {false, "礼品兑换失败，不存在的学生ID：" + students_not_found + "，更新失败的学生ID：" + students_failed};
} // Result redeem_gift


// ---- class RuleBusiness ----
void core::RuleBusiness::rebuild_cache(){
    cache_ = get_storage().rules().all();
    is_dirty_ = false;
}

core::RuleBusiness::RuleBusiness(){
    rebuild_cache();
}
const std::vector<points::RuleData>& core::RuleBusiness::all(){
    if(is_dirty_) rebuild_cache();
    return cache_;
}

std::optional<RuleData> find(std::uint32_t id){ return get_storage().rules(id); }

Result core::RuleBusiness::modify(const points::RuleData& rule){
    auto rule_id = rule.id;
    auto rule_opt = get_storage().rules().find(rule_id);
    if(!rule_opt.has_value())return {false, "规则不存在"};

    bool is_success = get_storage().rules().update(rule_id, rule);
    if(is_success){
        is_dirty_ = true;
        core::write_to_disk();
        return {is_success, "规则修改成功"};
    }
    return {false, "规则修改失败"};
}


// ---- class GiftBusiness ----
void core::GiftBusiness::rebuild_cache(){
    cache_ = get_storage().gifts().all();
    is_dirty_ = false;
}

core::GiftBusiness::GiftBusiness(){
    rebuild_cache();
} 

const std::vector<points::GiftData>& core::GiftBusiness::all(){
    if(is_dirty) rebuild_cache();
    return cache_;
}

std::optional<GiftData> find(std::uint32_t id){ return get_storage().gifts(id); }

Result core::GiftBusiness::modify(const points::GiftData& gift){
    auto gift_id = gift.id;
    auto gift_opt = get_storage().gifts().find(gift_id);
    if(!gift_opt.has_value())return {false, "规则不存在"};

    bool is_success = get_storage().gifts().update(gift_id, gift);
    if(is_success){
        is_dirty_ = true;
        core::write_to_disk();
        return {is_success, "礼品修改成功"};
    }
    return {false, "礼品修改失败"};
}
//---- endof class GiftBusiness ----
    
core::Business_Provider& business(){
    static Business_Provider business;
    return business;
}

void core::init(){
    get_storage();
    business();
    // Updater updater;
    // get_config();
    // if business().students.renew_old_score();
    // if (get_config().auto_check_update_) {  // bool
    //     bool is_old = updater.check_update.is_success;
    //     if (auto_update && get_config().auto_update_) updater.update;
    // }
}

// 写入磁盘
void core::write_to_disk(){
    get_storage().save();
}