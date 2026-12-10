-- Exports an Aseprite atlas to a PNG and generates a C file defining SPRITE_LIST.
--
-- Usage (run by `make`, see Makefile):
--   Aseprite.exe -b <in.aseprite> --script-param png=<out.png> --script-param c=<out.c> \
--       --script tools/aseprite_export.lua
--
-- Conventions:
--   * Every visible layer becomes one SPRITEX entry, named after the layer (upper-cased, any character that is not
--     a letter/digit becomes '_'). Entries are listed bottom-to-top, the order of Aseprite's layer stack.
--   * Each entry's rect is the tight bounding box of the layer's non-transparent pixels on frame 1, in canvas
--     coordinates, so it matches the exported PNG.
--   * Layers whose names start with '_' are exported to the PNG but get no SPRITEX entry (scratch/reference art).
--   * Hidden layers are skipped entirely (not in the PNG, no entry).
--   * Layers inside groups are included if they and every parent group are visible.
--   * Bounds layers: a layer named "<NAME>#box" (e.g. "COIN#box") sets the rect of sprite layer "<NAME>" to the
--     bounds of the box layer's filled pixels, instead of the tight fit, so a sprite can include empty space.
--     Box layers are never drawn into the PNG, whatever their visibility. The export fails if the sprite's art
--     extends outside its box, or if a box layer has no sprite layer with the matching name.

local png_path = app.params.png
local c_path = app.params.c
local spr = app.sprite
if not spr then error("aseprite_export.lua: no sprite open; pass the .aseprite file before --script") end
if not png_path or not c_path then error("aseprite_export.lua: missing --script-param png=... or c=...") end

local function fail(msg) error("aseprite_export.lua: " .. msg, 0) end

local function is_opaque(px, mode)
  if mode == ColorMode.RGB then return app.pixelColor.rgbaA(px) > 0
  elseif mode == ColorMode.GRAY then return app.pixelColor.grayaA(px) > 0
  else return px ~= spr.transparentColor end
end

-- Tight bounds of the cel's visible pixels, in canvas space, clipped to the canvas. nil if empty.
local function tight_bounds(cel)
  local img, pos, mode = cel.image, cel.position, spr.colorMode
  local x0, y0, x1, y1 = math.huge, math.huge, -1, -1
  for it in img:pixels() do
    if is_opaque(it(), mode) then
      local x, y = pos.x + it.x, pos.y + it.y
      if x >= 0 and y >= 0 and x < spr.width and y < spr.height then
        if x < x0 then x0 = x end
        if y < y0 then y0 = y end
        if x > x1 then x1 = x end
        if y > y1 then y1 = y end
      end
    end
  end
  if x1 < 0 then return nil end
  return x0, y0, x1 - x0 + 1, y1 - y0 + 1
end

-- Bounds of a #box layer. Its on-canvas pixels must form exactly one solid rectangle: a stray pixel anywhere on the
-- layer (easy to miss, especially on a faded layer) would otherwise silently stretch the sprite's rect. Pixels off the
-- canvas are ignored, as they are everywhere else. Returns nil if the layer has no on-canvas pixels.
local function box_bounds(cel, layer_name)
  local img, pos, mode = cel.image, cel.position, spr.colorMode
  local W = spr.width
  local filled, keys = {}, {}
  for it in img:pixels() do
    if is_opaque(it(), mode) then
      local x, y = pos.x + it.x, pos.y + it.y
      if x >= 0 and y >= 0 and x < W and y < spr.height then
        local k = y * W + x
        filled[k] = true
        table.insert(keys, k)
      end
    end
  end
  if #keys == 0 then return nil end

  -- Split into 4-connected blobs and measure each one.
  local blobs, done = {}, {}
  for _, start in ipairs(keys) do
    if not done[start] then
      local b = {x0 = math.huge, y0 = math.huge, x1 = -1, y1 = -1, n = 0}
      local stack = {start}
      done[start] = true
      while #stack > 0 do
        local k = table.remove(stack)
        local x, y = k % W, k // W
        b.n = b.n + 1
        if x < b.x0 then b.x0 = x end
        if y < b.y0 then b.y0 = y end
        if x > b.x1 then b.x1 = x end
        if y > b.y1 then b.y1 = y end
        for _, nk in ipairs({x > 0 and k - 1 or -1, x < W - 1 and k + 1 or -1, k - W, k + W}) do
          if nk >= 0 and filled[nk] and not done[nk] then
            done[nk] = true
            table.insert(stack, nk)
          end
        end
      end
      table.insert(blobs, b)
    end
  end

  local b = blobs[1]
  local w, h = b.x1 - b.x0 + 1, b.y1 - b.y0 + 1
  if #blobs == 1 and b.n == w * h then return b.x0, b.y0, w, h end

  table.sort(blobs, function(p, q) return p.n > q.n end)
  local parts = {}
  for i = 1, math.min(#blobs, 6) do
    local p = blobs[i]
    local pw, ph = p.x1 - p.x0 + 1, p.y1 - p.y0 + 1
    parts[i] = string.format("  x=%d y=%d w=%d h=%d (%d of %d pixels filled)", p.x0, p.y0, pw, ph, p.n, pw * ph)
  end
  if #blobs > 6 then table.insert(parts, string.format("  ...and %d more", #blobs - 6)) end
  fail(string.format("box layer '%s' must be one solid filled rectangle, but its pixels form %d shape(s):\n%s\n" ..
                     "Erase the stray pixels (or fill the gaps) and save.", layer_name, #blobs, table.concat(parts, "\n")))
end


-- Every non-group layer, depth first, with whether it and all its parent groups are visible.
local all_layers = {}
local function walk(layers, parent_visible)
  for _, layer in ipairs(layers) do
    local visible = parent_visible and layer.isVisible
    if layer.isGroup then walk(layer.layers, visible)
    else table.insert(all_layers, {layer = layer, visible = visible}) end
  end
end
walk(spr.layers, true)

-- #box layers, keyed by the name of the sprite layer they belong to. Their visibility doesn't matter.
local boxes, by_name = {}, {}
for _, l in ipairs(all_layers) do
  local base = l.layer.name:match("^(.*)#box$")
  if base then
    if boxes[base] then fail("more than one box layer for '" .. base .. "'") end
    boxes[base] = l.layer
  else
    by_name[l.layer.name] = true
  end
end
for base, _ in pairs(boxes) do
  if not by_name[base] then fail("box layer '" .. base .. "#box' has no sprite layer named '" .. base .. "'") end
end

local entries, seen = {}, {}
for _, l in ipairs(all_layers) do
  local layer = l.layer
  local name = layer.name
  if l.visible and not name:match("#box$") and name:sub(1, 1) ~= "_" then
    local tag = name:upper():gsub("[^%w]", "_")
    if tag:match("^%d") then tag = "_" .. tag end
    if seen[tag] then fail("duplicate sprite name '" .. tag .. "' (layer '" .. name .. "')") end
    seen[tag] = true

    local cel = layer:cel(1)
    local x, y, w, h
    if cel then x, y, w, h = tight_bounds(cel) end
    local box = boxes[name]
    if box then
      local bcel = box:cel(1)
      local bx, by, bw, bh
      if bcel then bx, by, bw, bh = box_bounds(bcel, box.name) end
      if not bx then fail("box layer '" .. box.name .. "' is empty on frame 1") end
      if x and (x < bx or y < by or x + w > bx + bw or y + h > by + bh) then
        fail(string.format("art of layer '%s' (x=%d y=%d w=%d h=%d) extends outside its box (x=%d y=%d w=%d h=%d)",
                           name, x, y, w, h, bx, by, bw, bh))
      end
      x, y, w, h = bx, by, bw, bh
    end
    if x then
      table.insert(entries, {tag = tag, x = x, y = y, w = w, h = h})
    else
      io.stderr:write("aseprite_export.lua: warning: layer '" .. name .. "' is empty on frame 1, skipped\n")
    end
  end
end

-- PNG: flatten the visible layers of the full canvas, so the rects above are valid texture coordinates. Box layers
-- are hidden for the save and restored afterwards.
local was_visible = {}
for _, box in pairs(boxes) do was_visible[box] = box.isVisible; box.isVisible = false end
spr:saveCopyAs(png_path)
for box, v in pairs(was_visible) do box.isVisible = v end

-- C file.
local src_name = app.fs.fileName(spr.filename)
local lines = {}
for i, e in ipairs(entries) do
  lines[i] = string.format("    SPRITEX(%s, AsepriteCenteredLit(AsepritePxTL(Vec2Lit(%d, %d)), Vec2Lit(%d, %d)))",
                           e.tag, e.x, e.y, e.w, e.h)
end
local width = 0
for _, l in ipairs(lines) do if #l > width then width = #l end end
for i, l in ipairs(lines) do
  lines[i] = l .. (i < #lines and (string.rep(" ", width - #l) .. " \\") or "")
end

local f = assert(io.open(c_path, "wb"))
f:write("// GENERATED FILE, DO NOT EDIT.\n")
f:write("// Generated by tools/aseprite_export.lua from " .. src_name .. " (one entry per layer). Rerun with `make`.\n\n")
if #lines == 0 then
  f:write("#define SPRITE_LIST\n")
else
  f:write("#define SPRITE_LIST" .. string.rep(" ", math.max(1, width - #"#define SPRITE_LIST" + 1)) .. "\\" .. "\n")
  f:write(table.concat(lines, "\n") .. "\n")
end
f:close()
print(string.format("aseprite_export.lua: %s -> %s, %s (%d sprites)", src_name, png_path, c_path, #entries))
