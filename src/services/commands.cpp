#include "commands.h"

#include <vector>

OrderCommands::OrderCommands(OrderTable& table) : table_(table) {}

std::size_t OrderCommands::remove_matching(const ISearch& criteria) {
    std::vector<uint64_t> ids;
    for (const auto& [id, order] : table_.items()) {
        if (criteria.matches(*order)) {
            ids.push_back(id);
        }
    }
    for (const uint64_t id : ids) {
        table_.remove(id);
    }
    return ids.size();
}
