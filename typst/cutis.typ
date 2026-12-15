// styling
#let underline_links(body) = {
  show link: self => underline(extent: 0.1em)[#self]
  body
}

// content types
#let heading_footer = context {
  set align(right)
  set text(10pt)

  let selector = selector(heading.where(level: 1)).before(here())
  let headings = query(selector)
  if (headings.len() == 0) {
    return
  }
  let heading = headings.last()
  heading.body
  [
    \[#counter(page).display(
      "1 of 1",
      both: true,
    )\]
  ]
}

#let banner(fsize, date: false) = align(center)[
  #title()
  #smallcaps[#context [#document.author.join(", ")]] \
  #text(size: fsize - 3pt, weight: "bold")[
    #if date [
      #smallcaps[
        #datetime.today().display("[day] [month repr:long] [year]")
      ]
    ]
  ]
]

// section types
#let section(section_heading, level: 1, body) = {
  heading(level: level, section_heading)
  body
}

// replacements
#let complete_arrows(body) = {
  show "->": sym.arrow.r
  show "<-": sym.arrow.l
  show "|^": sym.arrow.t
  show "|v": sym.arrow.b
  body
}

