

# HELPER FUNCTIONS

fail <- function(msg) {
  cat("ERROR:", msg, "\n", file = stderr())
  quit(save = "no", status = 1)
}

# First year (after year 0) where `cond` is TRUE, or NA if it never happens.
first_year <- function(cond, years) {
  hit <- which(cond & years > 0)
  if (length(hit) == 0) NA_real_ else years[hit[1]]
}

# COMMAND LINE ARGUMENTS

args <- commandArgs(trailingOnly = TRUE)
if (length(args) != 3) {
  fail("Usage: Rscript plot_policy.R <input_csv> <output_dir> <title>")
}
input_csv  <- args[1]
out_dir    <- args[2]
plot_title <- args[3]

if (!requireNamespace("ggplot2", quietly = TRUE)) {
  fail("Package 'ggplot2' is not installed. Run: install.packages(\"ggplot2\")")
}
suppressPackageStartupMessages(library(ggplot2))

if (!file.exists(input_csv)) fail(paste("Input file not found:", input_csv))

if (!dir.exists(out_dir)) {
  if (!dir.create(out_dir, recursive = TRUE)) {
    fail(paste("Could not create output folder:", out_dir))
  }
}

# READING IN DATA

df <- tryCatch(
  read.csv(input_csv, stringsAsFactors = FALSE, na.strings = c("NA", ""),
           strip.white = TRUE, check.names = FALSE),
  error = function(e) fail(paste("Could not read CSV:", conditionMessage(e)))
)
names(df) <- trimws(names(df))   # forgives stray spaces in the header

required <- c("policy_id", "policy_type", "scenario", "interest_rate", "year",
              "age", "survival_prob", "premium_this_year",
              "cumulative_premiums", "death_benefit", "value",
              "expected_benefit", "cumulative_payments_if_alive")
missing_cols <- setdiff(required, names(df))
if (length(missing_cols) > 0) {
  fail(paste("CSV is missing column(s):", paste(missing_cols, collapse = ", ")))
}
if (nrow(df) == 0) fail("CSV has a header but no data rows.")

numeric_cols <- c("interest_rate", "year", "age", "survival_prob",
                  "premium_this_year", "cumulative_premiums", "death_benefit",
                  "value", "expected_benefit", "cumulative_payments_if_alive")
for (col in numeric_cols) {
  # Preventing bugs if the column is all NA
  if (is.logical(df[[col]]) && all(is.na(df[[col]]))) {
    df[[col]] <- as.numeric(df[[col]])
  } else if (!is.numeric(df[[col]])) {
    fail(paste0("Column '", col, "' should be numeric but is not. ",
                "Check for stray text or spaces in the CSV."))
  }
}

# Picking one policy to plot

ids <- unique(df$policy_id)
if (length(ids) > 1) {
  cat("Note: CSV holds", length(ids), "policies; plotting policy", ids[1], "\n")
}
policy_id <- ids[1]
df <- df[df$policy_id == policy_id, ]

policy_type <- unique(df$policy_type)
if (length(policy_type) != 1) fail("Policy has more than one policy_type.")

# Scenarios, ordered from lowest to highest interest rate
scen_tbl  <- unique(df[, c("scenario", "interest_rate")])
scen_tbl  <- scen_tbl[order(scen_tbl$interest_rate), ]
scenarios <- scen_tbl$scenario
df$scenario <- factor(df$scenario, levels = scenarios)
multi <- length(scenarios) > 1

# Choosing what to plot based on the policy type

if (policy_type %in% c("WholeLife")) {
  series <- c("Reserve value" = "value",
              "Cumulative premiums" = "cumulative_premiums")
  show_death_benefit <- TRUE
} else if (policy_type == "TermLife") {
  series <- c("Cumulative premiums" = "cumulative_premiums")
  show_death_benefit <- TRUE
} else if (policy_type == "Annuity") {
  series <- c("Remaining value of payments" = "value",
              "Cumulative payments (if alive)" = "cumulative_payments_if_alive",
              "Purchase price" = "cumulative_premiums")
  show_death_benefit <- FALSE
} else {
  fail(paste("Unknown policy_type:", policy_type))
}

# Break-even year per scenario (NA if it never happens)
break_even <- sapply(scenarios, function(s) {
  d <- df[df$scenario == s, ]
  if (policy_type == "WholeLife") {
    first_year(d$value >= d$cumulative_premiums, d$year)
  } else if (policy_type == "Annuity") {
    first_year(d$cumulative_payments_if_alive >= d$cumulative_premiums, d$year)
  } else {
    NA_real_
  }
})

# PLOT 1

long <- do.call(rbind, lapply(names(series), function(label) {
  data.frame(year = df$year, scenario = df$scenario, series = label,
             amount = df[[series[[label]]]])
}))
long <- long[!is.na(long$amount), ]

p1 <- ggplot(long,
             aes(x = year, 
                 y = amount, 
                 color = series,
                linetype = scenario)) +
  geom_line(linewidth = 1) +
  scale_y_continuous(labels = scales::dollar) +
  labs(title = plot_title,
       subtitle = paste0(policy_type, " | policy #", policy_id),
       x = "Years since policy start", y = "Dollars",
       color = NULL, linetype = "Scenario") +
  theme_minimal(base_size = 12) +
  theme(legend.position = "bottom")

if (!multi) p1 <- p1 + guides(linetype = "none")

if (show_death_benefit) {
  p1 <- p1 + geom_hline(yintercept = max(df$death_benefit, na.rm = TRUE),
                        linetype = "dotted", color = "grey40") +
    annotate("text", x = min(df$year), y = max(df$death_benefit, na.rm = TRUE),
             label = "Death benefit", hjust = 0, vjust = -0.5,
             color = "grey40", size = 3.5)
}

# Break-even markers
be_rows <- which(!is.na(break_even))
if (length(be_rows) > 0) {
  be_pts <- do.call(rbind, lapply(be_rows, function(i) {
    d <- df[df$scenario == scenarios[i] & df$year == break_even[i], ]
    data.frame(year = break_even[i], amount = d$cumulative_premiums[1])
  }))
  p1 <- p1 + geom_point(data = be_pts, aes(x = year, y = amount),
                        inherit.aes = FALSE, shape = 21, size = 3.5,
                        fill = "white", stroke = 1.2)
}

plot_files <- character(0)
file1 <- file.path(out_dir, paste0("policy_", policy_id, "_", policy_type,
                                   "_value.png"))
tryCatch(ggsave(file1, p1, width = 8, height = 5, dpi = 150),
         error = function(e) fail(paste("Could not save plot:",
                                        conditionMessage(e))))
plot_files <- c(plot_files, file1)

# Payout graphs for termLife only

payout_prob <- rep(NA_real_, length(scenarios))
names(payout_prob) <- scenarios

if (policy_type == "TermLife") {
  df$payout_prob <- 1 - df$survival_prob
  last <- max(df$year)
  payout_prob <- sapply(scenarios, function(s) {
    d <- df[df$scenario == s & df$year == last, ]
    d$payout_prob[1]
  })

  p2 <- ggplot(df, aes(x = year, y = payout_prob, color = scenario)) +
    geom_line(linewidth = 1) +
    scale_y_continuous(labels = scales::percent, limits = c(0, NA)) +
    labs(title = plot_title,
         subtitle = "Probability the policy has paid out by each year",
         x = "Years since policy start", y = "Probability of payout",
         color = "Scenario") +
    theme_minimal(base_size = 12) +
    theme(legend.position = "bottom")
  if (!multi) p2 <- p2 + guides(color = "none")

  file2 <- file.path(out_dir, paste0("policy_", policy_id, "_", policy_type,
                                     "_payout_probability.png"))
  tryCatch(ggsave(file2, p2, width = 8, height = 5, dpi = 150),
           error = function(e) fail(paste("Could not save plot:",
                                          conditionMessage(e))))
  plot_files <- c(plot_files, file2)
}

# Creating summary file
# key=value lines; C++ can split each line at the first '='.

lines <- c(paste0("policy_id=", policy_id),
           paste0("policy_type=", policy_type),
           paste0("scenario_count=", length(scenarios)),
           paste0("plot=", normalizePath(plot_files, winslash = "/")))

for (i in seq_along(scenarios)) {
  d <- df[df$scenario == scenarios[i], ]
  final_prem <- d$cumulative_premiums[which.max(d$year)]
  lines <- c(lines,
    paste0("scenario_", i, "_label=", scenarios[i]),
    paste0("scenario_", i, "_interest_rate=", scen_tbl$interest_rate[i]),
    paste0("scenario_", i, "_total_premiums=", round(final_prem, 2)),
    paste0("scenario_", i, "_break_even_year=",
           ifelse(is.na(break_even[i]), "none", break_even[i])),
    paste0("scenario_", i, "_payout_probability=",
           ifelse(is.na(payout_prob[i]), "NA", round(payout_prob[i], 4))))
}

tryCatch(writeLines(lines, file.path(out_dir, "summary.txt")),
         error = function(e) fail(paste("Could not write summary:",
                                        conditionMessage(e))))

cat("Done. Plots saved to", out_dir, "\n")
quit(save = "no", status = 0)
