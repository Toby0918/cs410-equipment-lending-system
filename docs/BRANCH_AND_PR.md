# Branch naming and pull requests

Issue #31.

Pull main, then make the branch:

git checkout main
git pull
git checkout -b sprint1/equipment

Our branches so far are sprint0/build-and-test and sprint0/google-test, so this one is sprint1/equipment. The slides also showed names like feature/add-login, bugfix/order-total, and test/product-validation. Each branch should be one change.

Put the code and tests on the branch, then open a pull request into main. In the pull request, write Closes #4. Someone on the team approves it on GitHub before it gets merged.

## Pull request project status

When you open a pull request, confirm that it appears on the [Project 5 board](https://github.com/users/Toby0918/projects/2) and set its Status. The board automatically adds new open PRs and starts them in `Backlog`. Use the following statuses as the PR moves through review.

- `In Progress` for a draft or a PR that needs changes before review.
- `In Review` for a PR that is ready for review, including while it waits for approval.
- `Done` when the PR is merged or closed. GitHub's PR badge records whether it was merged or closed without merging.

Update and verify the board status whenever the PR changes stage.

## Pre-release review

Before publishing each Project 5 release, notify all current project teammates in Discord and ask them to review the release candidate. Include the candidate tag or commit, the release draft or PR, and the matching CI and test results. [Discord #project-5](https://discord.com/channels/1546915666207051836/1551781938086412308)

Give teammates time to review and follow the GitHub approval workflow above before publishing.
