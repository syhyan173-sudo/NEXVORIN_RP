export function normalizeRoleName(name) {
  return String(name ?? '')
    .toLowerCase()
    .replace(/[^a-z0-9]/g, '');
}

export function memberRoleIdsOf(member) {
  if (!member?.roles) return [];
  if (Array.isArray(member.roles)) return member.roles;
  if (member.roles.cache) return [...member.roles.cache.keys()];
  return [];
}

export function hasAdminPanelAccess({ roleIds = [], roleNames = [], allowedRoleIds = [], allowedRoleNames = [] }) {
  if (roleIds.length === 0) return false;
  if (allowedRoleIds.length > 0) {
    return roleIds.some((id) => allowedRoleIds.includes(id));
  }
  const allowed = new Set(allowedRoleNames);
  return roleNames.some((name) => allowed.has(normalizeRoleName(name)));
}
